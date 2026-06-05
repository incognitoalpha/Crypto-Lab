#include <stdio.h>
#include <openssl/des.h>

int main() {
    DES_cblock key = "12345678";
    DES_key_schedule schedule;

    DES_set_key_unchecked(&key, &schedule);

    unsigned char text[8] = "hello123";
    unsigned char cipher[8];
    unsigned char decrypted[9];

    DES_ecb_encrypt(
        (DES_cblock *)text,
        (DES_cblock *)cipher,
        &schedule,
        DES_ENCRYPT
    );

    DES_ecb_encrypt(
        (DES_cblock *)cipher,
        (DES_cblock *)decrypted,
        &schedule,
        DES_DECRYPT
    );

    decrypted[8] = '\0';

    printf("Encrypted: ");
    for(int i = 0; i < 8; i++) {
        printf("%02X", cipher[i]);
    }

    printf("\nDecrypted: %s\n", decrypted);

    return 0;
}
