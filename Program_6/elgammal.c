#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

bool isPrimitiveRoot(long long g, long long p) {
    bool seen[p];
    for (int i = 0; i < p; i++) seen[i] = false;

    long long val = 1;
    for (long long i = 1; i < p; i++) {
        val = (val * g) % p;
        if (seen[val]) return false;
        seen[val] = true;
    }
    return true;
}

int findPrimitiveRoots(long long p, long long roots[]) {
    int count = 0;
    for (long long g = 2; g < p; g++) {
        if (isPrimitiveRoot(g, p)) {
            roots[count++] = g;
        }
    }
    return count;
}

int main() {
    srand(time(NULL));

    long long p, g, x, y, k, M, C1, C2, decrypted;
    long long shared_sender, shared_receiver;

    printf("Enter a prime number p: ");
    scanf("%lld", &p);

    long long roots[100];
    int count = findPrimitiveRoots(p, roots);
    if (count == 0) {
        printf("No primitive roots found. Try a different prime.\n");
        return 1;
    }

    printf("\nPrimitive roots modulo %lld are:\n", p);
    for (int i = 0; i < count; i++)
        printf("%lld ", roots[i]);
    printf("\nChoose a primitive root g from above: ");
    scanf("%lld", &g);

    x = rand() % (p - 2) + 2;
    y = mod_pow(g, x, p);

    printf("\nPrivate key (x): %lld", x);
    printf("\nPublic key (y = g^x mod p): %lld", y);

    printf("\n\nEnter message M (as integer < %lld): ", p);
    scanf("%lld", &M);

    printf("Enter random integer k (1 < k < %lld): ", p);
    scanf("%lld", &k);

    C1 = mod_pow(g, k, p);
    shared_sender = mod_pow(y, k, p);
    C2 = (shared_sender * M) % p;

    printf("\nEncryption:");
    printf("\nC1 = %lld", C1);
    printf("\nC2 = %lld", C2);
    printf("\nShared Secret Key (Sender side - y^k mod p) = %lld", shared_sender);

    shared_receiver = mod_pow(C1, x, p);
    long long K_inv = mod_pow(shared_receiver, p - 2, p);
    decrypted = (C2 * K_inv) % p;

    printf("\n\nDecryption:");
    printf("\nShared Secret Key (Receiver side - C1^x mod p) = %lld", shared_receiver);
    printf("\nRecovered message = %lld", decrypted);

    if (shared_sender == shared_receiver)
        printf("\n\nShared secret keys match.");
    else
        printf("\n\nShared secret keys do NOT match.");

    if (decrypted == M)
        printf("\nMessage successfully decrypted.\n");
    else
        printf("\nDecryption failed.\n");

    return 0;
}
