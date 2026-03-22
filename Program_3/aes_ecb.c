#include <openssl/aes.h>
#include <stdio.h>
#include <string.h>

int main() {
    AES_KEY enc_key, dec_key;
    unsigned char key[16] = "1234567890abcdef";  
    unsigned char input[128], enc_out[128], dec_out[128];
    int len;

    printf("Enter plaintext (max 128 chars): ");
    fgets((char *)input, sizeof(input), stdin);
    len = strlen((char *)input);
    if (input[len - 1] == '\n') input[len - 1] = '\0';  // Remove newline
    len = strlen((char *)input);

    
    int padded_len = ((len + AES_BLOCK_SIZE - 1) / AES_BLOCK_SIZE) * AES_BLOCK_SIZE;
    unsigned char padded_input[128] = {0};
    memcpy(padded_input, input, len);

    AES_set_encrypt_key(key, 128, &enc_key);
    AES_set_decrypt_key(key, 128, &dec_key);

    for (int i = 0; i < padded_len; i += AES_BLOCK_SIZE) {
        AES_ecb_encrypt(padded_input + i, enc_out + i, &enc_key, AES_ENCRYPT);
    }

    printf("Encrypted (hex): ");
    for (int i = 0; i < padded_len; i++) printf("%02x", enc_out[i]);
    printf("\n");

    for (int i = 0; i < padded_len; i += AES_BLOCK_SIZE) {
        AES_ecb_encrypt(enc_out + i, dec_out + i, &dec_key, AES_DECRYPT);
    }

    printf("Decrypted: %s\n", dec_out);

    return 0;
}
