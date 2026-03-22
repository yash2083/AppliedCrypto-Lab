# Program 4: RSA Public Key Cryptography

## Overview
This directory contains the C implementation of the RSA algorithm for the encryption and decryption of textual or numerical messages.

## Source Code
* `rsa.c`

---

## Algorithm Explanation

RSA (Rivest-Shamir-Adleman) is one of the first and most widely used asymmetric public-key cryptosystems. It relies on the practical difficulty of factoring the product of two large prime numbers (the factoring problem).

### Key Generation Setup
1. **Choose Primes**: Select two distinct large prime numbers, `p` and `q`.
2. **Calculate Modulus (`n`)**: Let `n = p * q`. This `n` is used as the modulus for both the public and private keys. Its length, usually expressed in bits, is the key length.
3. **Calculate Totient (`phi`)**: Computes Carmichael's totient function, typically `phi = (p-1)*(q-1)`.
4. **Choose Public Exponent (`e`)**: Pick an integer `e` such that `1 < e < phi` and `gcd(e, phi) = 1` (i.e., `e` and `phi` are coprime).
5. **Determine Private Exponent (`d`)**: Calculate `d` as the modular multiplicative inverse of `e` modulo `phi` (meaning `(d * e) % phi = 1`).

**Public Key**: `(e, n)`
**Private Key**: `(d, n)`

### Encryption Procedure
When the sender wishes to transmit a message `M` (where `0 < M < n`), the ciphertext `C` is formed primarily through modular exponentiation:
`C ≡ (M ^ e) mod n`

### Decryption Procedure
The receiver, possessing the private key `d`, recovers the original plaintext `M` from the ciphertext `C` via:
`M ≡ (C ^ d) mod n`

RSA forms the backbone of secure internet communication (such as TLS/SSL), digital signatures, and secure key exchanges.

---

### Usage
```bash
gcc rsa.c -o rsa
./rsa
```
