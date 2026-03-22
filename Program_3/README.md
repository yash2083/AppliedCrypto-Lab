# Program 3: AES (Advanced Encryption Standard)

## Overview
This directory contains a C implementation utilizing the OpenSSL library to demonstrate the AES algorithm for secure data transmission.

## Source Code
* `aes_ecb.c`

---

## Algorithm Explanation

The Advanced Encryption Standard (AES) is a symmetric block cipher standard adopted by the U.S. government to replace DES. It encrypts data in fixed-size blocks of 128 bits and supports key lengths of 128, 192, and 256 bits.

**Key Operations in AES:**
Unlike the Feistel network used in DES, AES operates on a 4x4 column-major order matrix of bytes, known as the *state*. AES consists of several rounds (10 for a 128-bit key, 12 for 192-bit, 14 for 256-bit) involving four distinct transformation steps:

1. **SubBytes**: A non-linear byte substitution step where each byte in the state is replaced with another byte according to an S-box lookup table.
2. **ShiftRows**: A transposition step where each row of the state is shifted cyclically a certain number of steps (row 0 shifted by 0, row 1 by 1, row 2 by 2, row 3 by 3).
3. **MixColumns**: A linear mixing operation that operates on the columns of the state, combining the four bytes in each column.
4. **AddRoundKey**: Each byte of the state is XORed with a chunk of the round subkey (which is derived from the cipher key via the Key Schedule).

### Mode of Operation (ECB)
This implementation specifically simulates the **ECB (Electronic Codebook)** mode, which is the simplest mode where each block of plaintext is encrypted independently. It is highly parallelizable but does not provide good semantic security because identical plaintext blocks (e.g. image pixels of the same colour) encrypt to identical ciphertext blocks.

---

### Usage
*Note: Ensure OpenSSL development libraries are installed.*
```bash
gcc aes_ecb.c -o aes -lssl -lcrypto
./aes
```
