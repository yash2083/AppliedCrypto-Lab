# Program 1: Traditional Ciphers

## Overview
This directory contains two C code implementations demonstrating Traditional Ciphers:
1. **Caesar Cipher** (`caesar.c`)
2. **Rail Fence Cipher** (`railfence.c`)

---

## 1. Caesar Cipher (`caesar.c`)

### Algorithm Explanation
The Caesar Cipher is one of the simplest and most widely known encryption techniques. It is a type of substitution cipher in which each letter in the plaintext is replaced by a letter some fixed number of positions down the alphabet. 

**Encryption:**  
`E(x) = (x + n) mod 26`
Where `x` is the character to be encrypted, and `n` is the shift or key.

**Decryption:**  
`D(x) = (x - n) mod 26`

It involves replacing each character of the message by another character shifted by a fixed key value. It doesn't provide strong security and is vulnerable to brute force and frequency analysis attacks.

---

## 2. Rail Fence Cipher (`railfence.c`)

### Algorithm Explanation
The Rail Fence Cipher is a form of transposition cipher. Unlike substitution ciphers, transposition ciphers rearrange the characters linearly rather than changing their identities.

In the Rail Fence Cipher, the plaintext is written downwards and diagonally on successive "rails" of an imaginary fence, then moving up when the bottom rail is reached, down when the top is reached, and so on, until the whole plaintext is written out. Once the matrix is populated, the message is read off in rows to generate the ciphertext.

**Example with 3 rails for "HELLOWORLD":**
```
H . . . O . . . L . 
. E . L . W . R . D 
. . L . . . O . . . 
```
Reading row by row, the ciphertext becomes `HOL ELWRD LO`.

### Usage
```bash
gcc caesar.c -o caesar
./caesar

gcc railfence.c -o railfence
./railfence
```
