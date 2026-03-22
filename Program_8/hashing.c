#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

void compute_sha256(const char *message, unsigned char **digest, unsigned int *digest_len) {
    EVP_MD_CTX *mdctx;

    if((mdctx = EVP_MD_CTX_new()) == NULL) {
        printf("Error initializing context.\n");
        exit(1);
    }

    if(1 != EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL)) {
        printf("Error on init.\n");
        exit(1);
    }

    if(1 != EVP_DigestUpdate(mdctx, message, strlen(message))) {
        printf("Error on update.\n");
        exit(1);
    }

    if((*digest = (unsigned char *)OPENSSL_malloc(EVP_MD_size(EVP_sha256()))) == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    if(1 != EVP_DigestFinal_ex(mdctx, *digest, digest_len)) {
        printf("Error on final.\n");
        exit(1);
    }

    EVP_MD_CTX_free(mdctx);
}

int main() {
    char message[256];
    unsigned char *hash = NULL;
    unsigned int hash_len = 0;

    printf("--- Message Authentication with SHA-256 (Hashing) ---\n\n");
    printf("Enter the message to authenticate: ");
    
    if (fgets(message, sizeof(message), stdin) != NULL) {
        size_t len = strlen(message);
        if (len > 0 && message[len-1] == '\n') {
            message[len-1] = '\0';
        }

        compute_sha256(message, &hash, &hash_len);

        printf("\nOriginal Message: '%s'\n", message);
        printf("SHA-256 MAC Digest: ");
        for(unsigned int i = 0; i < hash_len; i++) {
            printf("%02x", hash[i]);
        }
        printf("\n\n=> The receiver will compute the hash of the received message. If the hashes match,\n=> the message is authenticated and its integrity is verified.\n");
        
        OPENSSL_free(hash);
    }
    return 0;
}
