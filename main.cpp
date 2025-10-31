#include <iostream>
#include <cstdint>
#include <string>
#include <bitset>
#include <iomanip>
#include <vector>
using namespace std;



const char IP[] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17,  9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

const char EXPANSION[] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1
};

const char SBOX[8][4][16] = {
    {
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    {
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    {
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    {
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    {
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3},
    },
    {
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13},
    },
    {
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12},
        },
    {
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
        }
};

const char PBOX[] = {
    16,  7, 20, 21,
    29, 12, 28, 17,
     1, 15, 23, 26,
     5, 18, 31, 10,
     2,  8, 24, 14,
    32, 27,  3,  9,
    19, 13, 30,  6,
    22, 11,  4, 25
};

const char FP[] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41,  9, 49, 17, 57, 25
};

const char PC1[] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,

    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4
};

const char PC2[] = {
    14, 17, 11, 24,  1,  5,
     3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8,
    16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

const char ITERATION_SHIFT[] = {
    1,  1,  2,  2,  2,  2,  2,  2,  1,  2,  2,  2,  2,  2,  2,  1
};

// handling conversions between string and uint64_t
uint64_t str_to_uint64(const std::string& text) 
{
    uint64_t block = 0;
    for (size_t i = 0; i < 8 && i < text.size(); ++i) 
    {
        block <<= 8;
        block |= static_cast<uint8_t>(text[i]);
    }
    
    block <<= 8 * (8 - text.size());
    return block;
}

string uint64_to_str(uint64_t block) {
    std::string text(8, '\0');
    for (int i = 7; i >= 0; --i) {
        text[i] = static_cast<char>(block & 0xFF);
        block >>= 8;
    }
    return text;
}

uint64_t binary_string_to_uint64(const std::string& bin) {
    uint64_t value = 0;
    for (char bit : bin) {
        value = (value << 1) | (bit - '0');
    }
    return value;
}

// helper functions
uint32_t left_circular_shift_28(uint32_t value, int shift) {
    return ((value << shift) | (value >> (28 - shift))) & 0x0FFFFFFF;
}

uint64_t permute(uint64_t block, const char* table, int block_size, int table_size)
{
    uint64_t output = 0;
    for (uint8_t i = 0; i < table_size; i++)
    {
        output <<= 1;
        output |= (uint64_t)((block >> (block_size - table[i])) & 0x1);
    }
    return output;
}

// Generate 16 round keys (48-bit each) from the 56-bit PC-1 output
vector<uint64_t> generate_round_keys(uint64_t key56)
{
    vector<uint64_t> round_keys(16);

    // Split into C and D (28 bits each). key56 has C in the high 28 bits, D in low 28 bits
    uint32_t C = (uint32_t)((key56 >> 28) & 0x0FFFFFFF);
    uint32_t D = (uint32_t)(key56 & 0x0FFFFFFF);

    for (int i = 0; i < 16; ++i)
    {
        // Left circular shifts per iteration schedule
        C = left_circular_shift_28(C, ITERATION_SHIFT[i]);
        D = left_circular_shift_28(D, ITERATION_SHIFT[i]);

        // Combine C and D into 56-bit
        uint64_t combined56 = ((uint64_t)C << 28) | (uint64_t)D;

        // Apply PC-2 to get 48-bit round key
        uint64_t round_key = permute(combined56, PC2, 56, 48);

        round_keys[i] = round_key;
    }

    return round_keys;
}

uint32_t sbox_substitution(uint64_t input)
{
    uint32_t output = 0;
    for (int i = 0; i < 8; i++)
    {
        uint8_t six_bits = (input >> (42 - 6*i)) & 0x3F; // Extract 6 bits
        uint8_t row = ((six_bits & 0x20) >> 4) | (six_bits & 0x01); // First and last bits
        uint8_t col = (six_bits >> 1) & 0x0F; // Middle four bits
        uint8_t sbox_value = SBOX[i][row][col];
        output = (output << 4) | sbox_value; // Append the 4-bit output
    }
    return output;
}

uint32_t mangler_function(uint32_t right, uint64_t key)
{
    uint64_t expanded = permute(right, EXPANSION, 32, 48);
    uint64_t xored = expanded ^ key;
    uint32_t s_boxed = sbox_substitution(xored);
    uint32_t p_boxed = permute(s_boxed, PBOX, 32, 32);
    return p_boxed;
}

uint64_t des_round(uint64_t block, uint64_t key)
{
    uint32_t left = (block >> 32) & 0xFFFFFFFF;
    uint32_t right = block & 0xFFFFFFFF;
    uint32_t new_right = left ^ mangler_function(right, key);
    uint64_t new_block = ((uint64_t)right << 32) | new_right;
    return new_block;
}   

int main()
{
    string mode_input,plntxt, hexin,key;

    char mode = 'E';
    cout << "Select mode: (E)ncrypt or (D)ecrypt [E]: ";
    cin >> mode_input;
    if (mode_input.size() > 0) mode = toupper(mode_input[0]);

    if (mode == 'E') 
    {
        cout << "Enter an 8 character string: ";
        cin >> plntxt;
        if (plntxt.size() == 0) 
        {
            // if user pressed enter after mode prompt, try reading again
            cin >> plntxt;
        }
    } else 
    {
        cout << "Enter ciphertext as 16-hex digits (e.g. 0123456789ABCDEF): ";
        string hexin;
        cin >> hexin;
        // parse hex into uint64 and convert to plaintext after decryption
        // store into plntxt later
        plntxt = hexin; // temporarily hold hex input
    }

    cout << "Enter 64-bit binary key: ";
    cin >> key;

    uint64_t binary_txt = str_to_uint64(plntxt);
    uint64_t binary_key = binary_string_to_uint64(key);
    uint64_t key_56bits = permute(binary_key, PC1, 64, 56);
    // Generate round keys (48-bit each)
    vector<uint64_t> round_keys = generate_round_keys(key_56bits);

    // Initial permutation on plaintext
    uint64_t ip = permute(binary_txt, IP, 64, 64);

    // 16 rounds of DES (use reverse key order for decryption)
    uint64_t block = ip;
    if (mode == 'E') 
    {
        for (int i = 0; i < 16; ++i)
        {
            block = des_round(block, round_keys[i]);
        }
    } else 
    {
        for (int i = 15; i >= 0; --i)
        {
            block = des_round(block, round_keys[i]);
        }
    }

    // After 16 rounds, swap halves
    uint32_t left = (block >> 32) & 0xFFFFFFFF;
    uint32_t right = block & 0xFFFFFFFF;
    uint64_t preoutput = ((uint64_t)right << 32) | left;

    // Final permutation
    uint64_t ciphertext = permute(preoutput, FP, 64, 64);

    if (mode == 'E') 
    {
        cout << "Ciphertext (hex): 0x" << hex << setw(16) << setfill('0') << ciphertext << dec << "\n";
    } else 
    {
        // For decryption, convert ciphertext into plaintext string
        uint64_t plain_block = permute(preoutput, FP, 64, 64); // shouldn't happen, but keep consistent
        // Actually ciphertext is `ciphertext` and preoutput is before final perm; to decrypt we reversed rounds so `ciphertext` variable currently holds the recovered plaintext after FP
        // Print plaintext as string
        string recovered = uint64_to_str(ciphertext);
        cout << "Recovered plaintext: '" << recovered << "'\n";
    }

    return 0;
}