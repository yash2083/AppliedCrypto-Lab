#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        exp = exp / 2;
    }
    return res;
}

int main() {
    long long P, G, a, b, attacker_c1, attacker_c2;
    
    printf("--- Diffie-Hellman Man-in-the-Middle Attack ---\n\n");
    
    // Choose primitive elements
    printf("Enter Prime Number (P): ");
    scanf("%lld", &P);
    printf("Enter Primitive Root (G) for P: ");
    scanf("%lld", &G);
    
    // Alice's generation
    printf("\n[Alice] Enter Private Key (a): ");
    scanf("%lld", &a);
    long long x = power(G, a, P); // Alice's public key
    
    // Bob's generation
    printf("[Bob] Enter Private Key (b): ");
    scanf("%lld", &b);
    long long y = power(G, b, P); // Bob's public key
    
    // Attacker's generation
    printf("\n[Attacker] Intercepting communication...\n");
    printf("[Attacker] Enter Private Key chosen to fool Alice (c1): ");
    scanf("%lld", &attacker_c1);
    long long attacker_x = power(G, attacker_c1, P); // Attacker public key for Alice
    
    printf("[Attacker] Enter Private Key chosen to fool Bob (c2): ");
    scanf("%lld", &attacker_c2);
    long long attacker_y = power(G, attacker_c2, P); // Attacker public key for Bob
    
    // Information exchange (intercepted)
    printf("\n[Exchange] Alice sends public key %lld to Bob, but it is intercepted by Attacker.\n", x);
    printf("[Exchange] Attacker forwards public key %lld to Bob instead.\n", attacker_x);
    
    printf("\n[Exchange] Bob sends public key %lld to Alice, but it is intercepted by Attacker.\n", y);
    printf("[Exchange] Attacker forwards public key %lld to Alice instead.\n", attacker_y);
    
    // Key calculation
    long long ka = power(attacker_y, a, P); // Alice computes shared key using attacker's forged public key
    long long kb = power(attacker_x, b, P); // Bob computes shared key using attacker's forged public key
    
    // Attacker computes shared keys
    long long attacker_ka = power(x, attacker_c2, P); // Attacker's shared key with Alice
    long long attacker_kb = power(y, attacker_c1, P); // Attacker's shared key with Bob
    
    printf("\n--- Results ---\n");
    printf("Alice's calculated shared secret: %lld\n", ka);
    printf("Bob's calculated shared secret:   %lld\n", kb);
    printf("Attacker's shared secret with Alice: %lld\n", attacker_ka);
    printf("Attacker's shared secret with Bob:   %lld\n", attacker_kb);
    
    if (ka == attacker_ka && kb == attacker_kb && ka != kb) {
        printf("\n=> MITM Attack Successful! Alice and Bob think they share a secret, but the attacker has distinct keys with both.\n");
    } else {
        printf("\n=> MITM Attack Failed or was not demonstrated correctly.\n");
    }

    return 0;
}
