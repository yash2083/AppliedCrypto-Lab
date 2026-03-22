# Program 5: Diffie-Hellman Key Exchange

## Overview
This directory contains the C implementation of the Diffie-Hellman Secure Key Exchange algorithm.

## Source Code
* `diffie.c`

---

## Algorithm Explanation

Diffie-Hellman (DH) is a method of securely exchanging cryptographic keys over a public channel and was one of the first public-key protocols. It enables two parties who have no prior knowledge of each other to jointly establish a shared secret key over an insecure channel. This key can then be used to encrypt subsequent communications using a symmetric key cipher.

### Procedure
1. **Public Parameters**: Both parties agree on two public parameters:
   - A large prime modulus `p`.
   - A primitive root modulo `p`, denoted as `g` (a generator).
2. **Private Keys**: 
   - Alice secretly chooses an integer `a` (where `1 <= a < p`).
   - Bob secretly chooses an integer `b` (where `1 <= b < p`).
3. **Public Keys**: 
   - Alice computes her public key `A = (g^a) mod p` and sends it to Bob.
   - Bob computes his public key `B = (g^b) mod p` and sends it to Alice.
4. **Shared Secret**:
   - Alice receives `B` and computes the shared secret `S_a = (B^a) mod p`.
   - Bob receives `A` and computes the shared secret `S_b = (A^b) mod p`.

Due to the properties of modular arithmetic, `S_a = S_b` since `(g^b)^a mod p` is mathematically identical to `(g^a)^b mod p`. The shared secret is established without transmitting the secret itself.

### Vulnerability
The basic Diffie-Hellman protocol is authenticated only implicitly; it does not verify the identity of the communicating parties, making it vulnerable to **Man-In-The-Middle (MITM)** attacks (demonstrated in Program 7).

---

### Usage
```bash
gcc diffie.c -o diffie
./diffie
```
