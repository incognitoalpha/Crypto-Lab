#include <stdio.h>
#include <string.h>
#include <openssl/aes.h>

int main() {

    char text[17];

    printf("Enter text (max 16 chars): ");
    scanf("%16s", text);

    unsigned char key[16] = "1234567890abcdef";

    AES_KEY encKey, decKey;

    AES_set_encrypt_key(key, 128, &encKey);
    AES_set_decrypt_key(key, 128, &decKey);

    unsigned char plain[16] = {0};
    unsigned char cipher[16];
    unsigned char decrypted[16];

    strncpy((char *)plain, text, 16);

    // Encrypt
    AES_encrypt(plain, cipher, &encKey);

    printf("\nEncrypted: ");
    for (int i = 0; i < 16; i++)
        printf("%02X ", cipher[i]);

    // Decrypt
    AES_decrypt(cipher, decrypted, &decKey);

    printf("\nDecrypted: %s\n", decrypted);

    return 0;
}