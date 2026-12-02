#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

int encode(char* fname, char* msg) { //пока не работает
    int fnameLen = strlen(fname);
    if (fnameLen < 5) {
        return 1;
    }
    if (strcmp(fname + fnameLen - 4, ".bmp") != 0) {
        return 1;
    }
    FILE *img = fopen(fname, "rb+");
    if (!img) {
        return 2;
    }
    fseek(img, 10, SEEK_SET);
    int headerOffset;
    fread(&headerOffset, sizeof(int), 1, img);
    if (fseek(img, headerOffset, SEEK_SET) != 0) {
        fclose(img);
        return 3;
    }
    fseek(img, 0, SEEK_END);
    int msgLen = (strlen(msg) + 1);
    if (ftell(img) < headerOffset + msgLen * 32) {
        fclose(img);
        return 4;
    }
    for (int i = 0; i < msgLen; i++) {
        uint8_t currentMsgByte = msg[i];
        for (int j = 0; j < 8; j++) {
            printf("%d ", currentMsgByte);
            fseek(img, headerOffset + i * 32 + j * 4, SEEK_SET);
            uint8_t currentFileByte = fgetc(img);
            fflush(img);
            fseek(img, -1, SEEK_CUR);
            if (currentMsgByte & 0x80) {
                fputc(fgetc(img) + 0x01, img);
            } else {
                fputc(fgetc(img) & 0xFE, img);
            }
            fflush(img);
            currentMsgByte <<= 1;
        }
    }
    fclose(img);
    return 0;
}

int decode(char* fname, char** msg) {
    int fnameLen = strlen(fname);
    if (fnameLen < 5) {
        *msg = "invalid file name";
        return 1;
    }
    if (strcmp(fname + fnameLen - 4, ".bmp") != 0) {
        *msg = "invalid file extention";
        printf("%s %s", fname, fname + fnameLen - 4);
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
    scanf_s("%s", fname);
    printf("message: ");
    scanf_s("%s", msg);
    printf("encode code: %d\n", encode(fname, msg));
    printf("decode code: %d\n", decode(fname, &msg));
    printf("Decoded message: %s\n", msg);
    return 0;
}
