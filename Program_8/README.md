# Program 8: Authentication Mechanism using Hashing Technique

## Overview
This directory contains a C implementation utilizing the OpenSSL `EVP` API to compute a secure cryptograhic hash for message authentication purposes.

## Source Code
* `hashing.c`

---

## Algorithm Explanation

A cryptographic hash function is a mathematical algorithm that maps data of arbitrary size to a bit array of a fixed size (the "hash" or "digest"). Hashing functions play a crucial role in modern cryptography, especially for message integrity and authentication.

### Characteristics of a Secure Hash Function
1. **Deterministic**: The same message always results in the same hash.
2. **Quick Computation**: The hash value is quick to compute for any given message.
3. **Pre-image Resistance (One-Way):** It is infeasible to gather the original message from its hash value.
4. **Second Pre-image Resistance**: It is infeasible to find a different message that yields the same hash as a given message.
5. **Collision Resistance**: It is theoretically highly improbable to find two strictly different messages that yield precisely the same hash.

### Authentication via Hashing (Simulation)
This specific program uses the **SHA-256** (Secure Hash Algorithm 256-bit) algorithm to simulate authentication. It uses the `EVP_MD_CTX` components of OpenSSL:
1. `EVP_MD_CTX_new()`: Initializes the hashing context.
2. `EVP_DigestInit_ex()`: Configures the context to use the SHA-256 algorithm.
3. `EVP_DigestUpdate()`: Feeds the plaintext message into the algorithm.
4. `EVP_DigestFinal_ex()`: Computes the definitive 256-bit hash and outputs it.

In real-world applications, this hash is often combined with a secret key to create a Message Authentication Code (HMAC) or symmetrically encrypted using RSA to create a digital signature. In either scenario, the receiver performs the identical hashing procedure on the message they receive. If their computed hash matches the transmitted digest, the receiver confirms the message's integrity and authenticity.

---

### Usage
*Note: Ensure OpenSSL development libraries are installed.*
```bash
gcc hashing.c -o hashing -I/opt/homebrew/opt/openssl/include -L/opt/homebrew/opt/openssl/lib -lssl -lcrypto
./hashing
```
