/*
 * Blowfish File Encryption Utility
 * Based on Paul Kocher's implementation from Bruce Schneier's "Applied Cryptography"
 * Enhanced for Windows CLI usage
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "blowfish.h"

#define BUFFER_SIZE 8192
#define BLOCK_SIZE 8

typedef enum {
    MODE_ENCRYPT,
    MODE_DECRYPT,
    MODE_TEST
} OperationMode;

void print_usage(const char* prog_name) {
    printf("\n=== Blowfish File Encryption Utility ===\n\n");
    printf("Usage: %s [options]\n\n", prog_name);
    printf("Options:\n");
    printf("  -e              Encrypt mode\n");
    printf("  -d              Decrypt mode\n");
    printf("  -t              Test mode (run self-test)\n");
    printf("  -i <file>       Input file\n");
    printf("  -o <file>       Output file\n");
    printf("  -k <password>   Encryption password/key (max 56 bytes)\n");
    printf("  -h              Show this help\n\n");
    printf("Examples:\n");
    printf("  %s -e -i document.txt -o document.enc -k MySecretPassword\n", prog_name);
    printf("  %s -d -i document.enc -o document.txt -k MySecretPassword\n", prog_name);
    printf("  %s -t\n\n", prog_name);
}

// Generate random IV (Initialization Vector) for CBC mode
void generate_iv(unsigned char* iv) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = (unsigned char)(rand() % 256);
    }
}

// XOR operation for CBC mode
void xor_block(unsigned char* block, const unsigned char* iv) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        block[i] ^= iv[i];
    }
}

// Encrypt file using Blowfish CBC mode
int encrypt_file(const char* input_file, const char* output_file, const unsigned char* key, int key_len) {
    FILE* fin = NULL;
    FILE* fout = NULL;
    BLOWFISH_CTX ctx;
    unsigned char buffer[BUFFER_SIZE];
    unsigned char iv[BLOCK_SIZE];
    unsigned char prev_cipher[BLOCK_SIZE];
    size_t bytes_read;
    int result = 0;

    // Open files
    fin = fopen(input_file, "rb");
    if (!fin) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", input_file);
        return -1;
    }

    fout = fopen(output_file, "wb");
    if (!fout) {
        fprintf(stderr, "Error: Cannot create output file '%s'\n", output_file);
        fclose(fin);
        return -1;
    }

    // Initialize Blowfish
    Blowfish_Init(&ctx, (unsigned char*)key, key_len);

    // Generate and write IV
    generate_iv(iv);
    if (fwrite(iv, 1, BLOCK_SIZE, fout) != BLOCK_SIZE) {
        fprintf(stderr, "Error: Cannot write IV to output file\n");
        result = -1;
        goto cleanup;
    }
    memcpy(prev_cipher, iv, BLOCK_SIZE);

    printf("Encrypting file '%s' -> '%s'...\n", input_file, output_file);

    // Process file in blocks
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, fin)) > 0) {
        // Pad last block if necessary
        if (bytes_read % BLOCK_SIZE != 0) {
            size_t padding = BLOCK_SIZE - (bytes_read % BLOCK_SIZE);
            memset(buffer + bytes_read, (unsigned char)padding, padding);
            bytes_read += padding;
        }

        // Encrypt each 8-byte block
        for (size_t i = 0; i < bytes_read; i += BLOCK_SIZE) {
            unsigned long* left = (unsigned long*)(buffer + i);
            unsigned long* right = (unsigned long*)(buffer + i + 4);
            
            // CBC mode: XOR with previous ciphertext
            xor_block(buffer + i, prev_cipher);
            
            // Encrypt
            Blowfish_Encrypt(&ctx, left, right);
            
            // Save ciphertext for next block
            memcpy(prev_cipher, buffer + i, BLOCK_SIZE);
        }

        // Write encrypted data
        if (fwrite(buffer, 1, bytes_read, fout) != bytes_read) {
            fprintf(stderr, "Error: Cannot write to output file\n");
            result = -1;
            goto cleanup;
        }
    }

    printf("Encryption completed successfully!\n");

cleanup:
    if (fin) fclose(fin);
    if (fout) fclose(fout);
    return result;
}

// Decrypt file using Blowfish CBC mode
int decrypt_file(const char* input_file, const char* output_file, const unsigned char* key, int key_len) {
    FILE* fin = NULL;
    FILE* fout = NULL;
    BLOWFISH_CTX ctx;
    unsigned char buffer[BUFFER_SIZE];
    unsigned char iv[BLOCK_SIZE];
    unsigned char prev_cipher[BLOCK_SIZE];
    unsigned char current_cipher[BLOCK_SIZE];
    size_t bytes_read;
    int result = 0;

    // Open files
    fin = fopen(input_file, "rb");
    if (!fin) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", input_file);
        return -1;
    }

    fout = fopen(output_file, "wb");
    if (!fout) {
        fprintf(stderr, "Error: Cannot create output file '%s'\n", output_file);
        fclose(fin);
        return -1;
    }

    // Initialize Blowfish
    Blowfish_Init(&ctx, (unsigned char*)key, key_len);

    // Read IV
    if (fread(iv, 1, BLOCK_SIZE, fin) != BLOCK_SIZE) {
        fprintf(stderr, "Error: Cannot read IV from input file\n");
        result = -1;
        goto cleanup;
    }
    memcpy(prev_cipher, iv, BLOCK_SIZE);

    printf("Decrypting file '%s' -> '%s'...\n", input_file, output_file);

    // Process file in blocks
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, fin)) > 0) {
        // Decrypt each 8-byte block
        for (size_t i = 0; i < bytes_read; i += BLOCK_SIZE) {
            unsigned long* left = (unsigned long*)(buffer + i);
            unsigned long* right = (unsigned long*)(buffer + i + 4);
            
            // Save current ciphertext
            memcpy(current_cipher, buffer + i, BLOCK_SIZE);
            
            // Decrypt
            Blowfish_Decrypt(&ctx, left, right);
            
            // CBC mode: XOR with previous ciphertext
            xor_block(buffer + i, prev_cipher);
            
            // Update previous ciphertext
            memcpy(prev_cipher, current_cipher, BLOCK_SIZE);
        }

        // For last block, remove padding
        if (feof(fin) && bytes_read >= BLOCK_SIZE) {
            unsigned char padding = buffer[bytes_read - 1];
            if (padding > 0 && padding <= BLOCK_SIZE) {
                // Verify padding
                int valid_padding = 1;
                for (int i = 1; i <= padding; i++) {
                    if (buffer[bytes_read - i] != padding) {
                        valid_padding = 0;
                        break;
                    }
                }
                if (valid_padding) {
                    bytes_read -= padding;
                }
            }
        }

        // Write decrypted data
        if (fwrite(buffer, 1, bytes_read, fout) != bytes_read) {
            fprintf(stderr, "Error: Cannot write to output file\n");
            result = -1;
            goto cleanup;
        }
    }

    printf("Decryption completed successfully!\n");

cleanup:
    if (fin) fclose(fin);
    if (fout) fclose(fout);
    return result;
}

int run_self_test() {
    BLOWFISH_CTX ctx;
    
    printf("\n=== Running Blowfish Self-Test ===\n\n");
    
    int result = Blowfish_Test(&ctx);
    
    if (result == 0) {
        printf("✓ Self-test PASSED\n");
        printf("  Algorithm is working correctly!\n\n");
        return 0;
    } else {
        printf("✗ Self-test FAILED\n");
        printf("  Algorithm implementation has errors!\n\n");
        return -1;
    }
}

int main(int argc, char* argv[]) {
    OperationMode mode = MODE_TEST;
    char* input_file = NULL;
    char* output_file = NULL;
    char* password = NULL;
    int show_help = 0;

    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-e") == 0) {
            mode = MODE_ENCRYPT;
        } else if (strcmp(argv[i], "-d") == 0) {
            mode = MODE_DECRYPT;
        } else if (strcmp(argv[i], "-t") == 0) {
            mode = MODE_TEST;
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "-k") == 0 && i + 1 < argc) {
            password = argv[++i];
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            show_help = 1;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    // Show help if requested or no arguments
    if (show_help || argc == 1) {
        print_usage(argv[0]);
        return 0;
    }

    // Run self-test mode
    if (mode == MODE_TEST) {
        return run_self_test();
    }

    // Validate required parameters for encryption/decryption
    if (!input_file || !output_file || !password) {
        fprintf(stderr, "Error: Missing required parameters!\n");
        print_usage(argv[0]);
        return 1;
    }

    // Validate password length
    int key_len = (int)strlen(password);
    if (key_len > MAXKEYBYTES) {
        fprintf(stderr, "Error: Password too long (max %d bytes)\n", MAXKEYBYTES);
        return 1;
    }
    if (key_len < 4) {
        fprintf(stderr, "Warning: Password is very short. Use at least 8 characters for security.\n");
    }

    // Execute operation
    int result;
    if (mode == MODE_ENCRYPT) {
        result = encrypt_file(input_file, output_file, (unsigned char*)password, key_len);
    } else {
        result = decrypt_file(input_file, output_file, (unsigned char*)password, key_len);
    }

    return result;
}

