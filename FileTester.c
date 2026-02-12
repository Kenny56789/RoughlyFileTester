#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct fileformat
{
    char* formatType;
    unsigned char signature[8];
    int sigLen;
} FileFormat;

FileFormat formats[] = {
    {"JPEG", {0xFF, 0xD8, 0xFF}, 3},
    {"PNG",  {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A}, 8},
    {"BMP",  {0x42, 0x4D}, 2},
    {"PDF",  {0x25, 0x50, 0x44, 0x46}, 4},
    {"ZIP",  {0x50, 0x4B, 0x03, 0x04}, 4}
};

#define FORMAT_COUNT (sizeof(formats) / sizeof(FileFormat))

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    unsigned char header[8];
    int bytesRead = fread(header, 1, 8, fp);
    fclose(fp);

    if (bytesRead == 0) {
        printf("File is empty or could not be read.\n");
        return EXIT_FAILURE;
    }

    bool found = false;
    int i;
    for (i = 0; i < FORMAT_COUNT; i++) {
        if (bytesRead >= formats[i].sigLen &&
            memcmp(header, formats[i].signature, formats[i].sigLen) == 0) {
                printf("This file appears to be [%s]!\n", formats[i].formatType);
                found = true;
                break;
            }
    }
    if (!found) {
        printf("Else file.\n");
    }
    return 0;
}