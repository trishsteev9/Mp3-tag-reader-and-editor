#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdint.h>

/* Structure to store individual ID3 frame header information */
typedef struct
{
    char id[5];             /* Frame ID such as TIT2, TPE1, TALB, etc. */
    unsigned int size;      /* Size of frame data */
    unsigned short flags;   /* Frame flags */
} FrameHeader;

/* Converts a 4-byte big-endian integer to the system's endian format */
int convert_endian(int val);

/* Function to display MP3 metadata (ID3 tag contents) */
void view_mp3(char *filename);

/* Function to edit a specific MP3 metadata field */
void edit_mp3(char *option, char *new_value, char *filename);

#endif
