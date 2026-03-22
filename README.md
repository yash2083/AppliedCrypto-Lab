# AC Lab (Advanced Cryptography) RVCE

This repository contains the C programs for the Advanced Cryptography Lab mapped meticulously as per the syllabus. 

### Directory Structure & Syllabus Mapping

Each program includes its respective source code(s) alongside a dedicated, detailed `README.md` that explores the theoretical algorithm and cryptographic mechanisms running behind the code.

| Program No. | Directory | Description | Source Code File(s) |
| :---: | :--- | :--- | :--- |
| **1** | [`Program_1/`](./Program_1) | Implement working of Traditional Ciphers | `caesar.c` & `railfence.c` |
| **2** | [`Program_2/`](./Program_2) | Implement secure data transmission using DES algorithm | `des.c` |
| **3** | [`Program_3/`](./Program_3) | Implement secure data transmission using AES algorithm | `aes_ecb.c` |
| **4** | [`Program_4/`](./Program_4) | Implement an RSA algorithm for Encryption and Decryption of Text Message | `rsa.c` |
| **5** | [`Program_5/`](./Program_5) | Implement Secure Key Exchange using Diffie-Hellman Key exchange | `diffie.c` |
| **6** | [`Program_6/`](./Program_6) | Implement Secure Key Exchange using Elgamal Cryptographic System | `elgammal.c` |
| **7** | [`Program_7/`](./Program_7) | Implement the Man-in-the-Middle attack in the secure key exchange process | `mitm.c` |
| **8** | [`Program_8/`](./Program_8) | Implement authentication mechanism using Hashing Technique | `hashing.c` |

---

## Getting Started

To explore the algorithm explanations and how to run a specific code, navigate into the respective program directory and view its `README.md` document.

For example, to view the details on the highly secure AES algorithm:
```bash
cd Program_3
cat README.md
```

### General Compilation

* Usually, standard C programs can be compiled cleanly using `gcc file.c -o file`. 
* Programs requiring complex powers and math (like `mitm.c` or elements of RSA) might need the math library appended: `-lm`.
* Programs requiring OpenSSL APIs (`aes_ecb.c`, `hashing.c`) need the OpenSSL crypto libraries appended during compilation: `-lssl -lcrypto`. 
*(If on macOS using Homebrew, you may need to specify explicit paths via `-I/opt/homebrew/opt/openssl/include -L/opt/homebrew/opt/openssl/lib`).*
