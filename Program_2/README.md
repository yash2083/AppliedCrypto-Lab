# Program 2: DES (Data Encryption Standard)

## Overview
This directory contains the C implementation demonstrating the encryption via the Data Encryption Standard (DES) algorithm.

## Source Code
* `des.c`

---

## Algorithm Explanation

The Data Encryption Standard (DES) is a symmetric-key block cipher developed in the 1970s. It encrypts data in blocks of 64 bits using a 56-bit key. Note that the original key is 64 bits, but 8 bits are used for parity checking, paring the effective key length down to 56 bits.

**Key Steps in DES:**
1. **Initial Permutation (IP)**: Transforms the 64-bit plaintext into two 32-bit halves (Left and Right).
2. **Feistel Structure (16 Rounds)**: The core of the algorithm involves 16 rounds of processing. Each round uses a different 48-bit subkey derived from the original 56-bit key.
   In each round:
   - The Right half (`R`) is expanded from 32 bits to 48 bits using an Expansion Permutation (`E`).
   - It is XORed with the 48-bit round subkey (`K`).
   - The 48-bit result is passed through 8 Substitution Boxes (S-boxes), which shrink it back to 32 bits.
   - The 32-bit result enters a straight Permutation (`P`).
   - The final 32 bits are XORed with the Left half (`L`) to become the new Right half (`R`).
   - The original Right half becomes the new Left half (`L`).
3. **Final Permutation (FP)**: The reverse of the Initial Permutation, applied to the combined Left and Right halves from the 16th round to produce the 64-bit ciphertext block.

### Security
Due to modern computational advancements, DES's 56-bit key space is susceptible to brute-force attacks and is no longer recommended for secure applications. It has been replaced by the Advanced Encryption Standard (AES) or 3DES.

---

### Usage
```bash
gcc des.c -o des
./des
```
