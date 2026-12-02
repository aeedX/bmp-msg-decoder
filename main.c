#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

int decode(char* fname, char** msg) {
    int fnameLen = strlen(fname);
    if (fnameLen < 5) {
        *msg = "invalid file name";
        return 1;
    }
    if (strcmp(fname + fnameLen - 4, ".bmp") != 0) {
        *msg = "invalid file name";
        return 1;
    }
    FILE *img = fopen(fname, "rb");
    if (!img) {
        *msg = "error opening file";
        return 2;
    }
    fseek(img, 10, SEEK_SET);
    int headerOffset;
    fread(&headerOffset, sizeof(int), 1, img);
    if (fseek(img, headerOffset, SEEK_SET) != 0) {
        *msg = "error seeking to data";
        fclose(img);
        return 3;
    }

    int currentFileByte = 0;
    uint8_t currentMsgByte = 0;
    size_t i = 0;
    int currentMsgBitCount = 0;
    while ((currentFileByte = fgetc(img)) != EOF) {
        if (i % 4 == 0) {
            currentMsgByte = (currentMsgByte << 1) + (currentFileByte & 1);
            currentMsgBitCount++;
        }
        if (currentMsgBitCount == 8) {
            currentMsgBitCount = 0;
            *(*msg + i / 32) = currentMsgByte;
            if (currentMsgByte == '\0') {
                fclose(img);
                return 0;
            } else {
                currentMsgByte = 0;
            }
        }
        i++;
    }
    fclose(img);
    return 0;
}

int main() {
    char fname[256];
    char* msg = malloc(256);
    printf("file: ");
    scanf("%s", fname);
    decode(fname, &msg);
    printf("Decoded message: %s\n", msg);
    return 0;
}
