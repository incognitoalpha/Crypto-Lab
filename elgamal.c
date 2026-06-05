#include <stdio.h>

int power(int base, int exp, int mod) {
    int result = 1;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp /= 2;
    }

    return result;
}

int main() {

    int p, g;
    int aPrivate, bPrivate;
    int aPublic, bPublic;
    int k;
    int c1, secretA, secretB;

    printf("Enter prime number p: ");
    scanf("%d", &p);

    printf("Enter generator g: ");
    scanf("%d", &g);

    printf("Enter Party A private key: ");
    scanf("%d", &aPrivate);

    printf("Enter Party B private key: ");
    scanf("%d", &bPrivate);

    // Public keys
    aPublic = power(g, aPrivate, p);
    bPublic = power(g, bPrivate, p);

    printf("\nParty A Public Key = %d\n", aPublic);
    printf("Party B Public Key = %d\n", bPublic);

    // Ephemeral key
    printf("\nEnter random session key k: ");
    scanf("%d", &k);

    // A computes
    c1 = power(g, k, p);
    secretA = power(bPublic, k, p);

    printf("\nParty A sends c1 = %d\n", c1);
    printf("Party A Secret = %d\n", secretA);

    // B computes
    secretB = power(c1, bPrivate, p);

    printf("Party B Secret = %d\n", secretB);

    if (secretA == secretB)
        printf("\nKey Exchange Successful\n");
    else
        printf("\nKey Exchange Failed\n");

    return 0;
}