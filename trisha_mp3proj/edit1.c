/*The edit part of this project allows modifying the metadata stored inside an MP3 file using the ID3v2 tag format.
The user can update specific fields such as the title, artist, album, year, genre, or comment.

The edit function works by reading each ID3 frame from the original file and copying it into a temporary file. 
When it encounters the frame that matches the user-selected tag (for example, TIT2 for title), it replaces the old data
 with the new text provided. All other frames remain unchanged. After updating, the temporary file is renamed back to the 
 original, completing the edit operation.
 Trisha Steeven S
 19-11-2025
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mp3.h"

/* Convert a 4-byte big-endian integer to host endian format */
int convert_endian(int val)
{
    unsigned char *bytes = (unsigned char *)&val;
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

/* Edit ID3 tag frame in an MP3 file */
void edit_mp3(char *option, char *new_value, char *filename)
{
    /* Open original MP3 file */
    FILE *oldfp = fopen(filename, "rb");
    if (!oldfp)
    {
        printf("Error: Cannot open %s\n", filename);
        return;
    }

    /* Open temporary file where edited content will be written */
    FILE *newfp = fopen("temp.mp3", "wb");
    if (!newfp)
    {
        printf("Error: Cannot create temp.mp3\n");
        fclose(oldfp);
        return;
    }

    /* Read ID3 header (first 10 bytes) */
    unsigned char header[10];
    if (fread(header, 1, 10, oldfp) != 10)
    {
        printf("Error: Failed to read ID3 header.\n");
        fclose(oldfp);
        fclose(newfp);
        remove("temp.mp3");
        return;
    }
    fwrite(header, 1, 10, newfp);

    /* Determine which frame ID corresponds to the provided edit option */
    char target_id[5], field_name[20];

    if (strcmp(option, "-t") == 0) { strcpy(target_id, "TIT2"); strcpy(field_name, "TITLE"); }
    else if (strcmp(option, "-a") == 0) { strcpy(target_id, "TPE1"); strcpy(field_name, "ARTIST"); }
    else if (strcmp(option, "-A") == 0) { strcpy(target_id, "TALB"); strcpy(field_name, "ALBUM"); }
    else if (strcmp(option, "-y") == 0) { strcpy(target_id, "TYER"); strcpy(field_name, "YEAR"); }
    else if (strcmp(option, "-m") == 0) { strcpy(target_id, "TCON"); strcpy(field_name, "GENRE"); }
    else if (strcmp(option, "-c") == 0) { strcpy(target_id, "COMM"); strcpy(field_name, "COMMENT"); }
    else
    {
        /* Invalid edit option */
        printf("Unknown tag option: %s\n", option);
        fclose(oldfp);
        fclose(newfp);
        remove("temp.mp3");
        return;
    }

    int edited = 0; /* Flag to check if tag was edited */

    /* Process each frame until the ID3 tag ends */
    while (1)
    {
        FrameHeader frame = {0};

        /* Read 4-byte frame ID */
        if (fread(frame.id, 1, 4, oldfp) != 4)
            break;

        frame.id[4] = '\0';

        /* Stop if padding (zero bytes) starts */
        if (frame.id[0] == 0)
            break;

        /* Read frame size and flags */
        if (fread(&frame.size, 4, 1, oldfp) != 1 ||
            fread(&frame.flags, 2, 1, oldfp) != 1)
            break;

        /* Convert size from big-endian */
        frame.size = convert_endian(frame.size);

        /* Check if this is the frame we want to update */
        if (strcmp(frame.id, target_id) == 0)
        {
            /* Print the selected edit information */
            printf("\n---------------------------------------------------------------\n");
            printf("                    SELECTED EDIT DETAILS\n");
            printf("---------------------------------------------------------------\n");
            printf("              SELECTED EDIT OPTION\n");
            printf("--------------CHANGE THE %-8s--------------\n", field_name);
            printf("%-8s : %s\n", field_name, new_value);

            /* Write frame header into new file */
            fwrite(frame.id, 1, 4, newfp);

            /* Calculate new size for the updated frame */
            unsigned char encoding = 0;
            unsigned char lang[3] = {'e', 'n', 'g'};
            const char desc = '\0';

            int new_size = (strcmp(target_id, "COMM") == 0)
                           ? 1 + 3 + 1 + strlen(new_value)  /* COMMENT frame structure */
                           : 1 + strlen(new_value);         /* Text frames */

            int size_be = convert_endian(new_size);

            fwrite(&size_be, 4, 1, newfp);
            fwrite(&frame.flags, 2, 1, newfp);
            fwrite(&encoding, 1, 1, newfp);

            /* Extra fields needed for COMMENT frame */
            if (strcmp(target_id, "COMM") == 0)
            {
                fwrite(lang, 1, 3, newfp);
                fwrite(&desc, 1, 1, newfp);
            }

            /* Write updated text into frame */
            fwrite(new_value, 1, strlen(new_value), newfp);

            /* Skip old frame data from the original file */
            fseek(oldfp, frame.size, SEEK_CUR);

            edited = 1;

            printf("----------%s CHANGED SUCCESSFULLY----------\n", field_name);
            printf("---------------------------------------------------------------\n");
        }
        else
        {
            /* For other frames, simply copy as-is */

            fwrite(frame.id, 1, 4, newfp);

            int size_be = convert_endian(frame.size);
            fwrite(&size_be, 4, 1, newfp);
            fwrite(&frame.flags, 2, 1, newfp);

            char *data = malloc(frame.size);
            if (!data)
            {
                printf("Memory allocation failed.\n");
                fclose(oldfp);
                fclose(newfp);
                remove("temp.mp3");
                return;
            }

            fread(data, 1, frame.size, oldfp);
            fwrite(data, 1, frame.size, newfp);
            free(data);
        }
    }

    /* Copy remaining audio data */
    unsigned char ch;
    while (fread(&ch, 1, 1, oldfp) == 1)
        fwrite(&ch, 1, 1, newfp);

    /* Close files */
    fclose(oldfp);
    fclose(newfp);

    /* Replace original MP3 with edited one */
    remove(filename);
    rename("temp.mp3", filename);

    /* Inform user if the frame to be edited was not found */
    if (!edited)
        printf("Tag %s not found in file.\n", target_id);
}
