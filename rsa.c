#include <stdio.h>
#include <string.h>

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int mod_pow(int base, int exp, int mod) {
    int result = 1;

    for (int i = 0; i < exp; i++) {
        result = (result * base) % mod;
    }

    return result;
}

int mod_inverse(int e, int phi) {
    for (int d = 1; d < phi; d++) {
        if ((e * d) % phi == 1)
            return d;
    }
    return -1;
}

int main() {

    int p, q;

    printf("Enter prime p: ");
    scanf("%d", &p);

    printf("Enter prime q: ");
    scanf("%d", &q);

    int n = p * q;
    int phi = (p - 1) * (q - 1);

    int e;
    printf("Enter e: ");
    scanf("%d", &e);

    while (gcd(e, phi) != 1) {
        printf("e must be coprime with %d. Enter again: ", phi);
        scanf("%d", &e);
    }

    int d = mod_inverse(e, phi);

    printf("\nPublic Key  = (%d, %d)\n", e, n);
    printf("Private Key = (%d, %d)\n", d, n);

    char msg[100];

    getchar();  // consume newline left by scanf

    printf("\nEnter message: ");
    gets(msg);


    int len = strlen(msg);
    int encrypted[100];

    printf("\nEncrypted: ");

    for (int i = 0; i < len; i++) {
        encrypted[i] = mod_pow(msg[i], e, n);
        printf("%d ", encrypted[i]);
    }

    printf("\nDecrypted: ");

    for (int i = 0; i < len; i++) {
        printf("%c", (char)mod_pow(encrypted[i], d, n));
    }

    printf("\n");

    return 0;
}