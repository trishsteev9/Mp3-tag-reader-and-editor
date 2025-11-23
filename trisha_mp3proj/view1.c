/*The view part of this project reads and displays the metadata stored inside an MP3 file using the ID3v2 tag format. 
An MP3 file contains details such as the song title, artist name, album name, year, genre, and comments.
The view function works by reading each ID3 frame from the MP3 file, extracting the text information, 
and storing it temporarily in separate variables. After processing all frames, the collected details are displayed 
clearly to the user.

Trisha Steeven S
19-11-2025
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"

void view_mp3(char *filename)
{
    // Open MP3 file in binary read mode
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        perror("Error opening file");
        return;
    }

    // Skip the ID3v2 header (first 10 bytes: "ID3", version, flags, size)
    fseek(fp, 10, SEEK_SET);

    unsigned char frame_header[10];

    // Buffers to store extracted fields
    char title[200] = "", artist[200] = "", album[200] = "";
    char year[20] = "", genre[100] = "", comment[300] = "";

    // Read ID3 frames one by one (each frame header is 10 bytes)
    while (fread(frame_header, 1, 10, fp) == 10)
    {
        // If the first byte is 0 → No more frames
        if (frame_header[0] == 0)
            break;

        // Extract frame ID (first 4 bytes)
        char frame_id[5];
        strncpy(frame_id, (char *)frame_header, 4);
        frame_id[4] = '\0';

        // Extract frame size (bytes 4–7, big endian)
        unsigned int size = (frame_header[4] << 24) |
                            (frame_header[5] << 16) |
                            (frame_header[6] << 8) |
                            (frame_header[7]);

        // If frame has no data → skip it
        if (size == 0)
            continue;

        // Allocate memory to read frame data
        unsigned char *data = malloc(size + 1);
        if (!data)
        {
            printf("Memory allocation failed.\n");
            fclose(fp);
            return;
        }

        // Read frame data
        fread(data, 1, size, fp);
        data[size] = '\0';

        // Text frames start with an encoding byte (0 or 1)
        char *text = (char *)(data + 1);

        // Check which tag this frame contains and copy it
        if (strcmp(frame_id, "TIT2") == 0)
            strncpy(title, text, sizeof(title) - 1);
        else if (strcmp(frame_id, "TPE1") == 0)
            strncpy(artist, text, sizeof(artist) - 1);
        else if (strcmp(frame_id, "TALB") == 0)
            strncpy(album, text, sizeof(album) - 1);
        else if (strcmp(frame_id, "TYER") == 0)
            strncpy(year, text, sizeof(year) - 1);
        else if (strcmp(frame_id, "TCON") == 0)
            strncpy(genre, text, sizeof(genre) - 1);

        // Handle comment (COMM) frame separately
        else if (strcmp(frame_id, "COMM") == 0)
        {
            /*
                COMM frame structure:
                [0]   : encoding byte
                [1-3] : language (e.g., "eng")
                [4...] : description until '\0'
                [desc_end+1...] : actual comment text
            */

            // Skip encoding + language
            int i = 1 + 3;

            // Skip description until null terminator
            while (i < size && data[i] != 0)
                i++;

            // Skip the null terminator
            i++;

            // Extract comment text (only printable characters)
            int j = 0;
            for (; i < size && j < sizeof(comment) - 1; i++)
            {
                if (data[i] >= 32 && data[i] <= 126)
                    comment[j++] = data[i];
            }
            comment[j] = '\0';
        }

        // Free allocated memory for this frame
        free(data);
    }

    // Close file after reading all frames
    fclose(fp);

    // Display results
    printf("---------------------------------------------------------------\n");
    printf("\t\tSELECTED VIEW DETAILS\n");
    printf("---------------------------------------------------------------\n\n");
    printf("\tMP3 TAG READER AND EDITOR FOR ID3v2\n\n");

    printf("TITLE   : %s\n", strlen(title) ? title : "N/A");
    printf("ARTIST  : %s\n", strlen(artist) ? artist : "N/A");
    printf("ALBUM   : %s\n", strlen(album) ? album : "N/A");
    printf("YEAR    : %s\n", strlen(year) ? year : "N/A");
    printf("GENRE   : %s\n", strlen(genre) ? genre : "N/A");
    printf("COMMENT : %s\n", strlen(comment) ? comment : "N/A");

    printf("\n---------------------------------------------------------------\n");
    printf("\tDETAILS DISPLAYED SUCCESSFULLY\n");
    printf("---------------------------------------------------------------\n");
}
