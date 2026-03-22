# Program 6: Elgamal Cryptographic System

## Overview
This directory contains the C implementation demonstrating the Elgamal asymmetric key encryption algorithm.

## Source Code
* `elgammal.c`

---

## Algorithm Explanation

The Elgamal Encryption System is an asymmetric key algorithm built on Diffie-Hellman key exchange. It provides an effective public-key cryptography scheme that relies on the difficulty of solving the discrete logarithm problem.

### Key Generation Setup
1. **Public Parameters**: Select a large prime `p` and a primitive root generator `g`.
2. **Receiver's Keys**: The receiver chooses a private key `x` (where `1 <= x < p-1`) and computes the public key `y = (g^x) mod p`. The public key consists of `(p, g, y)` and the private key is `x`.

### Encryption Operation (Sender)
When an external party wants to send a message `M` (where `0 <= M < p-1`):
1. The sender chooses a random ephemeral key `k` (where `1 <= k < p-1`).
2. The sender computes the ciphertext components `C1` and `C2`:
   - `C1 = (g^k) mod p` (This is effectively the sender's ephemeral public key).
   - `C2 = (M * (y^k)) mod p` (Here, `y^k` acts as the shared secret masking the message).
3. The sender transmits the ciphertext pair `(C1, C2)`.

### Decryption Operation (Receiver)
When the receiver receives `(C1, C2)`:
1. They compute the shared secret using their private key: `(C1^x) mod p`.
   *(Notice that `C1^x = (g^k)^x = g^(kx) = y^k`, which is exactly the mask used by the sender).*
2. They calculate the modular multiplicative inverse of the shared secret, `(C1^x)^-1 mod p`.
3. They retrieve the original message `M = (C2 * (C1^x)^-1) mod p`.

### Security
Elgamal relies on the discrete logarithm problem's hardness and provides semantic security because every encryption includes a random ephemeral variable `k`. The same plaintext encrypted multiple times under the same public key yields completely different ciphertexts.

---

### Usage
```bash
gcc elgammal.c -o elgammal
./elgammal
```
