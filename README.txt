DES Implementation (school project)

Overview:
This project contains a basic implementation of the Data Encryption Standard (DES) in C++.
The implementation provides:
- Encryption of plaintext
- Decryption of hexadecimal

Files:
- main.cpp : Single-file implementation of DES (encryption) with key scheduling.

Build:
This project was compiled with g++. A VS Code build task is included in the workspace. From PowerShell you can run:
C:\msys64\ucrt64\bin\g++.exe -g main.cpp -o main.exe

Usage:
1. Run the compiled executable (main.exe).
2. Select mode when prompted: (E)ncrypt or (D)ecrypt.
	- Encrypt mode (E): Enter an 8-character plaintext string when prompted. The program converts this string into a 64-bit block, performs initial permutation, 16 rounds using generated round keys, and outputs ciphertext as 16 hex digits.
	- Decrypt mode (D): Enter a 16-hex-digit ciphertext (e.g. 0123456789ABCDEF). Enter the same 64-bit binary key used to encrypt. The program will apply the inverse operation by running the DES rounds with the generated round keys in reverse order and output the recovered plaintext string.
3. When prompted for the key, enter a 64-character string of '0' and '1' representing the key bits. The program uses PC-1 to drop parity bits and produce the 56-bit internal key for key scheduling.

Input formats and notes:
- Plaintext: exactly 8 ASCII characters. The program uses `str_to_uint64` to convert to a 64-bit block.
- Key: a 64-character string of '0' and '1'. The current prompt in `main.cpp` still mentions a longer message; ensure you provide 64 bits (including parity bits if desired). The DES key schedule uses PC-1 to drop parity and produce the 56-bit internal key.

Limitations:
- No input validation is performed; malformed keys or short plaintext may produce incorrect results or undefined behavior.

Next improvements (optional):
- Add input validation and clearer prompts (e.g., accept hex keys, enforce key length).
- Add support for hex key input and better error messages.
- Add file I/O for encrypting/decrypting files or larger data (CBC/ECB modes).
- Changing a mode of operation to something that isn't ECB to increase security. Maybe OFB or CFB.