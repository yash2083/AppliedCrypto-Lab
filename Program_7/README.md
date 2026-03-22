# Program 7: Man-in-the-Middle Attack on Diffie-Hellman

## Overview
This directory contains the C implementation simulating a **Man-in-the-Middle (MITM)** attack on the Diffie-Hellman key exchange algorithm.

## Source Code
* `mitm.c`

---

## Algorithm Explanation

A Man-in-the-Middle (MITM) attack is an active eavesdropping attack where an attacker secretly relays and possibly alters communications between two parties who believe they are directly communicating with each other. 

The original Diffie-Hellman protocol successfully establishes a shared secret over an insecure channel, but it lacks authentication. Since neither party verifies who they are receiving keys from, an attacker can intercept the messages and substitute their own public keys. 

### MITM Attack Flow on Diffie-Hellman
1. **Alice and Bob** agree on public parameters `p` (prime) and `g` (generator).
2. **Alice** generates a private key `a` and computes her public key `A = (g^a) mod p`.
3. **Bob** generates a private key `b` and computes his public key `B = (g^b) mod p`.
4. **The Attacker intercepts the keys**:
   - Alice sends `A` to Bob. The attacker intercepts `A`.
   - The attacker calculates a forged public key `C1` using a private key `c1` and sends it to Bob instead.
   - Bob sends `B` to Alice. The attacker intercepts `B`.
   - The attacker calculates another forged public key `C2` using a private key `c2` and sends it to Alice instead.
5. **Key Calculation**:
   - Alice receives `C2` (thinking it's Bob's) and computes their shared secret `S_a = (C2^a) mod p`.
   - Bob receives `C1` (thinking it's Alice's) and computes their shared secret `S_b = (C1^b) mod p`.
   - The attacker computes `(A^c2) mod p` to share a secret with Alice, and `(B^c1) mod p` to share a secret with Bob.

### Outcome
Alice and Bob believe they have successfully established a secure internal channel. Instead, Alice has a secure channel with the attacker, and the attacker has a secure channel with Bob. The attacker can now decrypt Alice's messages, observe/modify them, and re-encrypt them for Bob. 

This reinforces why modern secure communications combine Diffie-Hellman with digital signatures (like RSA or ECDSA) or certificate infrastructures to provide **authenticated key exchanges**.

---

### Usage
```bash
gcc mitm.c -o mitm -lm
./mitm
```
