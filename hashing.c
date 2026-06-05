#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

#define HASH_SIZE 65

void hashPassword(char password[], char hash[]) {

    unsigned char digest[SHA256_DIGEST_LENGTH];

    SHA256(
        (unsigned char *)password,
        strlen(password),
        digest
    );

    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(hash + i * 2, "%02x", digest[i]);
    }

    hash[64] = '\0';
}

int main() {

    int choice;

    printf("1. Register\n");
    printf("2. Login\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    char username[50];
    char password[50];
    char hash[HASH_SIZE];

    if (choice == 1) {

        printf("\n--- Registration ---\n");

        printf("Username: ");
        scanf("%s", username);

        printf("Password: ");
        scanf("%s", password);

        hashPassword(password, hash);

        FILE *file = fopen("users.txt", "a");

        fprintf(file, "%s %s\n", username, hash);

        fclose(file);

        printf("User Registered Successfully!\n");
    }

    else if (choice == 2) {

        printf("\n--- Login ---\n");

        printf("Username: ");
        scanf("%s", username);

        printf("Password: ");
        scanf("%s", password);

        hashPassword(password, hash);

        FILE *file = fopen("users.txt", "r");

        char storedUser[50];
        char storedHash[HASH_SIZE];

        int found = 0;

        while (fscanf(file, "%s %s", storedUser, storedHash) != EOF) {

            if (strcmp(username, storedUser) == 0) {

                found = 1;

                if (strcmp(hash, storedHash) == 0)
                    printf("Login Successful!\n");
                else
                    printf("Wrong Password!\n");

                break;
            }
        }

        fclose(file);

        if (!found)
            printf("User Not Found!\n");
    }

    else {
        printf("Invalid Choice!\n");
    }

    return 0;
}