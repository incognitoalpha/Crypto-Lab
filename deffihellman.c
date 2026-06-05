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
    int alicePrivate, bobPrivate;
    int alicePublic, bobPublic;
    int aliceSecret, bobSecret;

    // Public values
    printf("Enter prime number p: ");
    scanf("%d", &p);

    printf("Enter primitive root g: ");
    scanf("%d", &g);

    // Private keys
    printf("Enter Alice's private key: ");
    scanf("%d", &alicePrivate);

    printf("Enter Bob's private key: ");
    scanf("%d", &bobPrivate);

    // Public keys
    alicePublic = power(g, alicePrivate, p);
    bobPublic = power(g, bobPrivate, p);

    printf("\nAlice Public Key = %d\n", alicePublic);
    printf("Bob Public Key   = %d\n", bobPublic);

    // Shared secret
    aliceSecret = power(bobPublic, alicePrivate, p);
    bobSecret = power(alicePublic, bobPrivate, p);

    printf("\nAlice Secret Key = %d\n", aliceSecret);
    printf("Bob Secret Key   = %d\n", bobSecret);

    if (aliceSecret == bobSecret)
        printf("\nKey Exchange Successful\n");
    else
        printf("\nKey Exchange Failed\n");

    return 0;
}