#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// jpeg
bool jpegCheck(char* fileName) {
    FILE* fp = fopen(fileName, "rb");
    if (fp == NULL) {
        perror("fopen");
        printf("Could not open file (%s)\n", fileName);
        exit(EXIT_FAILURE);
    }

    const int jpeg_MAGIC_NUM_BYTES = 3;
    unsigned char jpeg_magicNumber[jpeg_MAGIC_NUM_BYTES] = {0};
    unsigned char jpeg_expectedMagicNumber[jpeg_MAGIC_NUM_BYTES] = {
        0xFF, 0xD8, 0xFF
    };

    int numRead = fread(jpeg_magicNumber, 1, jpeg_MAGIC_NUM_BYTES, fp);
    if (numRead != jpeg_MAGIC_NUM_BYTES) {
        printf("Could not read the first 3 bytes!\n");
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    fclose(fp);

    if (memcmp(jpeg_magicNumber, jpeg_expectedMagicNumber, jpeg_MAGIC_NUM_BYTES) == 0) {
        return true;
    } else {
        return false;
    }
}

// png
bool pngCheck(char* fileName) {
    FILE* fp = fopen(fileName, "rb");
    if (fp == NULL) {
        perror("fopen");
        printf("Could not open file (%s)\n", fileName);
        exit(EXIT_FAILURE);
    }

    const int png_MAGIC_NUM_BYTES = 8;
    unsigned char png_magicNumber[png_MAGIC_NUM_BYTES] = {0};
    unsigned char png_expectedMagicNumber[png_MAGIC_NUM_BYTES] = {
        0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A
    };

    int numRead = fread(png_magicNumber, 1, png_MAGIC_NUM_BYTES, fp);
    if (numRead != png_MAGIC_NUM_BYTES) {
        printf("Could not read the first %d bytes!\n", png_MAGIC_NUM_BYTES);
        fclose(fp);
        exit(EXIT_FAILURE);
    }
    fclose(fp);

    if (memcmp(png_magicNumber, png_expectedMagicNumber, png_MAGIC_NUM_BYTES) == 0) {
        return true;
    } else {
        return false;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }
    char* fileName = argv[1];
    if (jpegCheck(fileName)) {
        printf("Maybe a jpeg picture!\n");
        return EXIT_SUCCESS;
    }
    if (pngCheck(fileName)) {
        printf("Maybe a png picture!\n");
        return EXIT_SUCCESS;
    }
    printf("Neither jpeg nor png picture!\n");
    return EXIT_SUCCESS;
}