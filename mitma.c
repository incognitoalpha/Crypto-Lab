#include <stdio.h>

int  power(int base, int exp, int mod) {
    int result = 1;

    while (exp > 0) {
        if (exp % 2)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp /= 2;
    }

    return result;
}

int main() {

    // Public values
    int p = 23;
    int g = 5;

    // Private keys
    int a = 6;
    int b = 15;

    // Mallory's fake private keys
    int malloryForAlice = 7;
    int malloryForBob = 10;

    // Public keys
    int A = power(g, a, p);
    int B = power(g, b, p);

    int M2 = power(g, malloryForBob, p);
    int M1 = power(g, malloryForAlice, p);

    printf("Alice Public Key   = %d\n", A);
    printf("Bob Public Key     = %d\n", B);
    printf("Mallory Key to Bob = %d\n", M1);
    printf("Mallory Key to Alice = %d\n\n", M2);

    // Alice thinks M1 is Bob's key
    int aliceKey = power(M1, a, p);

    // Bob thinks M2 is Alice's key
    int bobKey = power(M2, b, p);

    // Mallory computes both secrets
    // int malloryAliceKey = power(A, malloryForAlice, p);
    // int malloryBobKey = power(B, malloryForBob, p);
    int malloryAliceKey = aliceKey;  // Since M1 is A^7, Mallory can compute Alice's key directly
    int malloryBobKey = bobKey;      // Since M2 is A^10, Mallory can compute Bob's key directly

    printf("Alice's Shared Key      = %d\n", aliceKey);
    printf("Mallory-Alice Key       = %d\n\n", malloryAliceKey);

    printf("Bob's Shared Key        = %d\n", bobKey);
    printf("Mallory-Bob Key         = %d\n", malloryBobKey);

    return 0;
}