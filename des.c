#include <stdio.h>
#include <string.h>
#include <openssl/des.h>

int main() {

    char text[9];

    printf("Enter text (max 8 chars): ");
    scanf("%8s", text);

    DES_cblock key = {
        0x23, 0x45, 0x67, 0x89,
        0xAB, 0xCD, 0xEF, 0x01
    };

    DES_key_schedule ks;
    DES_set_key_checked(&key, &ks);

    DES_cblock plain = {0};
    DES_cblock cipher, decrypted;

    strncpy((char *)plain, text, 8);

    // Encrypt
    DES_ecb_encrypt(&plain, &cipher, &ks, DES_ENCRYPT);

    printf("\nEncrypted: ");
    for (int i = 0; i < 8; i++)
        printf("%02X ", cipher[i]);

    // Decrypt
    DES_ecb_encrypt(&cipher, &decrypted, &ks, DES_DECRYPT);

    printf("\nDecrypted: %s\n", decrypted);

    return 0;
}