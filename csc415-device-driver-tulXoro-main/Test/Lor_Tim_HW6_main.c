/**************************************************************
* Class:  CSC-415-01 Spring 2023
* Name: Tim Lor
* Student ID: 921465737
* GitHub ID: tulXoro
* Project: Assignment 6 – Device Driver
*
* File: Lor_Tim_HW6_main.c
*
* Description: Uses the device driver to encrypt or decrypt a string
*
**************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define ENCRYPT 0
#define DECRYPT 1

int main() {
    int fd;
    char string[100];
    char option[100];
    int32_t key;

    fd = open("/dev/alphcypher", O_RDWR);
    if (fd < 0) {
        printf("Failed to open the device\n");
        return -1;
    }

    printf("Enter a string to encrypt or decrypt: ");
    scanf("%[^\n]%*c", string);

    printf("Enter a key: ");
    scanf("%d", &key);

    

    printf("Enter 'encrypt' or 'decrypt': ");
    scanf("%s", option);

    if (strcmp(option, "encrypt") == 0) {
        ioctl(fd, ENCRYPT, key);
    } else if (strcmp(option, "decrypt") == 0) {
        ioctl(fd, DECRYPT, key);
    } else {
        printf("Invalid option\n");
        return -1;
    }

    write(fd, string, strlen(string));

    read(fd, string, strlen(string));
    printf("The string is: %s\n", string);

    close(fd);
    return 0;
}