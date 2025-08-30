#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

unsigned char* encryptDecrypt(const unsigned char *input_data, size_t input_len, const unsigned char *key, size_t key_len) {
    if (input_data == NULL || key == NULL || input_len == 0 || key_len == 0) {
        return NULL;
    }
    unsigned char *output_data = (unsigned char *)malloc(input_len);
    if (output_data == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < input_len; ++i) {
        output_data[i] = input_data[i] ^ key[i % key_len];
    }

    return output_data;
}

const unsigned char flag[] = "\x1b\x1b\x2d\x72\x35\x07\x46\x7b\x1d\x31\x7c\x08\x3e\x08\x6e\x62\x0d\x26\x0f\x6e\x2a\x04\x64\x40\x53\x6e";
const unsigned char key[] = "YnJ1aA==";

int main() {
    int pfd[2];
    
    if (pipe(pfd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    if (dup2(pfd[0], 69) == -1) {
        perror("dup2");
        exit(EXIT_FAILURE);
    }
    close(pfd[0]);
    char buffer[100];
    ssize_t bytes_read;

    while ((bytes_read = read(69, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        
        if (buffer[bytes_read - 1] == '\n') {
            buffer[bytes_read - 1] = '\0';
        }

        if (strcmp(buffer, "/flag") == 0) {
            const size_t flag_len = sizeof(flag) - 1;
            const size_t key_len = sizeof(key) - 1;
            unsigned char *decrypted = encryptDecrypt(flag, flag_len, key, key_len);
            
            if (decrypted != NULL) {
                for (size_t i = 0; i < flag_len; ++i) {
                    printf("%c", decrypted[i]);
                }
                free(decrypted);
            }
        }
    }

    if (bytes_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    close(pfd[1]);

    return 0;
}
