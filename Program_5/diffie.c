#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function for modular exponentiation: (base^exp) % mod
long long modPower(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Check if g is a primitive root modulo p
bool isPrimitiveRoot(long long g, long long p) {
    bool seen[p];
    for (int i = 0; i < p; i++)
        seen[i] = false;

    for (long long power = 1, value = g % p; power < p; power++) {
        if (seen[value])
            return false;
        seen[value] = true;
        value = (value * g) % p;
    }

    return true;
}

// Find and return all primitive roots of prime p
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
    long long p, g, a, b, A, B, sharedKey1, sharedKey2;

    printf("Enter a prime number (p): ");
    scanf("%lld", &p);


    long long roots[100];
    int rootCount = findPrimitiveRoots(p, roots);

    if (rootCount == 0) {
        printf("No primitive roots found. Please enter a valid prime number.\n");
        return 1;
    }


    printf("\nPrimitive roots modulo %lld are:\n", p);
    for (int i = 0; i < rootCount; i++) {
        printf("%lld ", roots[i]);
    }
    printf("\nChoose a primitive root (g): ");
    scanf("%lld", &g);


    srand(time(NULL));
    a = rand() % (p - 2) + 1; // 1 <= a < p
    b = rand() % (p - 2) + 1; // 1 <= b < p

    printf("\nPrivate key of a: %lld\n", a);
    printf("Private key of Bob b: %lld\n", b);


    A = modPower(g, a, p);
    B = modPower(g, b, p);

    printf("\nPublic key of (A = g^a mod p): %lld\n", A);
    printf("Public key of (B = g^b mod p): %lld\n", B);


    sharedKey1 = modPower(B, a, p); 
    sharedKey2 = modPower(A, b, p); 

    printf("\nShared secret computed by Alice: %lld\n", sharedKey1);
    printf("Shared secret computed by Bob:   %lld\n", sharedKey2);

    if (sharedKey1 == sharedKey2)
        printf("\nKey exchange successful. Shared secret key established.\n");
    else
        printf("\nKey exchange failed.\n");

    return 0;
}

