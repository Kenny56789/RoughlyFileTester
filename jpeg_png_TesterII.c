#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

bool checkFile(char* fileName, unsigned char* expected, int len) {
    FILE* fp = fopen(fileName, "rb");
    if (fp == NULL) {
        perror("fopen");
        return false;
    }
    unsigned char buffer[len];
    int numRead = fread(buffer, 1, len, fp);
    fclose(fp);

    if (numRead != len) return false;

    return memcmp(buffer, expected, len) == 0;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned char jpegSig[] = {0xFF, 0xD8, 0xFF};
    unsigned char pngSig[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

    char* fileName = argv[1];
    if (checkFile(fileName, jpegSig, sizeof(jpegSig))) {
        printf("Maybe a jpeg picture!\n");
    } else if (checkFile(fileName, pngSig, sizeof(pngSig))) {
        printf("Maybe a png picture!\n");
    } else {
        printf("Neither jpeg nor png picture!\n");
    }
    
    return EXIT_SUCCESS;
}