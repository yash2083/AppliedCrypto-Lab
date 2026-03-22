#include <stdio.h>

int modExp(int base, int exp, int mod) {
    long long result = 1;
    long long b = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * b) % mod;
        b = (b * b) % mod;
        exp /= 2;
    }
    return (int)result;
}


int modInverse(int e, int phi) {
    int t = 0, newt = 1;
    int r = phi, newr = e;
    while (newr != 0) {
        int q = r / newr;
        int temp = newt;
        newt = t - q * newt;
        t = temp;

        temp = newr;
        newr = r - q * newr;
        r = temp;
    }
    if (r > 1) return -1;
    if (t < 0) t += phi;
    return t;
}


int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {

    int p = 61, q = 53;
    int n = p * q;               
    int phi = (p - 1) * (q - 1); 


    int e = 17; 
    int d = modInverse(e, phi);

    if (d == -1) {
        printf("Error: No modular inverse for e = %d and phi = %d\n", e, phi);
        return 1;
    }


    printf("Public Key:  (e = %d, n = %d)\n", e, n);
    printf("Private Key: (d = %d, n = %d)\n\n", d, n);


    int msg;
    printf("Enter a number to encrypt (1 to %d): ", n - 1);
    scanf("%d", &msg);


    if (msg <= 0 || msg >= n) {
        printf("Error: Message must be between 1 and %d\n", n - 1);
        return 1;
    }
    if (gcd(msg, n) != 1) {
        printf("Error: Message must be coprime with n = %d\n", n);
        return 1;
    }

    int encrypted = modExp(msg, e, n);
    if (encrypted == msg) {
        printf("Warning: Encrypted message equals original (fixed point). Choose another number.\n");
        return 1;
    }

    int decrypted = modExp(encrypted, d, n);

    printf("Encrypted message: %d\n", encrypted);
    printf("Decrypted message: %d\n", decrypted);

    return 0;
}

