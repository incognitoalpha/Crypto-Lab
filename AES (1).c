#include <stdio.h>
#include <openssl/aes.h>

int main() {
    AES_KEY enc_key, dec_key;

    unsigned char plaintext[16] = "helloworld123456";
    unsigned char key[16] = "1234567890abcdef";
    unsigned char cipher[16];
    unsigned char decrypted[17];

    AES_set_encrypt_key(key, 128, &enc_key);
    AES_set_decrypt_key(key, 128, &dec_key);

    AES_encrypt(plaintext, cipher, &enc_key);
    AES_decrypt(cipher, decrypted, &dec_key);

    decrypted[16] = '\0';

    printf("Encrypted: ");
    for(int i = 0; i < 16; i++) {
        printf("%02X", cipher[i]);
    }

    printf("\nDecrypted: %s\n", decrypted);

    return 0;
}
