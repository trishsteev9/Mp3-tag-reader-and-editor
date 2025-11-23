/*The main.c file serves as the central controller of the MP3 tag reader and editor project.
It validates user commands, checks the file format, and calls the appropriate functions for viewing or editing MP3 metadata.

The program supports three operations:

Help (--help) – Displays all available commands.

View (-v) – Reads and shows MP3 tag details by calling the view_mp3() function.

Edit (-e) – Updates a specific MP3 tag (title, artist, album, year, genre, or comment) using the edit_mp3() function.

Before performing any operation, main.c checks:
whether the arguments are valid,
whether the file has a .mp3 extension,
whether the file contains a valid ID3v2.3 header.
If all checks pass, it processes the user request and ensures smooth switching between view and edit functionalities.
Trisha Steeven S
19-11-2025
*/
#include <stdio.h>
#include <string.h>
#include <strings.h> // for strcasecmp
#include "mp3.h"

int main(int argc, char *argv[])
{
    FILE *fp;
    unsigned char header[10];

    /* If no arguments are passed, show usage error */
    if (argc == 1)
    {
        printf("---------------------------------------------------------------\n");
        printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
        printf("USAGE :\n");
        printf("To view please pass like   : ./a.out -v mp3filename\n");
        printf("To edit please pass like   : ./a.out -e -t/-a/-A/-y/-m/-c changing_text mp3filename\n");
        printf("To get help pass like      : ./a.out --help\n");
        printf("---------------------------------------------------------------\n");
        return 1;
    }

    /* Display help menu if --help is used */
    if (strcmp(argv[1], "--help") == 0)
    {
        printf("---------------------------------------------------------------\n");
        printf("\t\t\t--HELP MENU--\n");
        printf("---------------------------------------------------------------\n");
        printf("1. -v -> to view mp3 file contents\n");
        printf("2. -e -> to edit mp3 file contents\n");
        printf("\t2.1. -t -> to edit song title\n");
        printf("\t2.2. -a -> to edit artist name\n");
        printf("\t2.3. -A -> to edit album name\n");
        printf("\t2.4. -y -> to edit year\n");
        printf("\t2.5. -m -> to edit content\n");
        printf("\t2.6. -c -> to edit comment\n");
        printf("---------------------------------------------------------------\n");
        return 0;
    }

    /* Check if the first argument is either -v or -e */
    if ((strcmp(argv[1], "-v") != 0) && (strcmp(argv[1], "-e") != 0))
    {
        printf("---------------------------------------------------------------\n");
        printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
        printf("USAGE :\n");
        printf("To view please pass like   : ./a.out -v mp3filename\n");
        printf("To edit please pass like   : ./a.out -e -t/-a/-A/-y/-m/-c changing_text mp3filename\n");
        printf("To get help pass like      : ./a.out --help\n");
        printf("---------------------------------------------------------------\n");
        return 1;
    }

    /* ---------------------- VIEW SECTION ---------------------- */
    if (strcmp(argv[1], "-v") == 0)
    {
        /* For viewing, exactly 3 arguments must be passed */
        if (argc != 3)
        {
            printf("Error: Missing MP3 filename for view operation.\n");
            return 1;
        }

        const char *filename = argv[2];

        /* Check file extension must be .mp3 */
        const char *dot = strrchr(filename, '.');
        if (!dot || strcasecmp(dot, ".mp3") != 0)
        {
            printf("Error: '%s' does not have a valid .mp3 extension.\n", filename);
            return 1;
        }

        /* Open the MP3 file */
        fp = fopen(filename, "rb");
        if (!fp)
        {
            perror("Error opening file");
            return 1;
        }

        /* Read first 10 bytes of ID3 header */
        if (fread(header, 1, 10, fp) != 10)
        {
            printf("Error: Could not read ID3 header.\n");
            fclose(fp);
            return 1;
        }

        /* Check if file starts with "ID3" */
        if (strncmp((char *)header, "ID3", 3) != 0)
        {
            printf("Error: No ID3 tag found in '%s'.\n", filename);
            fclose(fp);
            return 1;
        }

        /* Check if version is ID3v2.3.0 */
        if (!(header[3] == 3 && header[4] == 0))
        {
            printf("Error: Unsupported ID3 version (expected 03 00).\n");
            fclose(fp);
            return 1;
        }

        fclose(fp);

        /* Call the view function from mp3.h */
        view_mp3((char *)filename);
    }

    /* ---------------------- EDIT SECTION ---------------------- */
    else if (strcmp(argv[1], "-e") == 0)
    {
        /* For editing, exactly 5 arguments must be passed */
        if (argc != 5)
        {
            printf("Error: Invalid edit syntax.\n");
            printf("Usage: ./a.out -e -t/-a/-A/-y/-m/-c changing_text mp3filename\n");
            return 1;
        }

        const char *option = argv[2];
        const char *new_text = argv[3];
        const char *filename = argv[4];

        /* Check file extension */
        const char *dot = strrchr(filename, '.');
        if (!dot || strcasecmp(dot, ".mp3") != 0)
        {
            printf("Error: '%s' does not have a valid .mp3 extension.\n", filename);
            return 1;
        }

        /* Check if provided edit option is valid */
        if (strcmp(option, "-t") && strcmp(option, "-a") && strcmp(option, "-A") &&
            strcmp(option, "-y") && strcmp(option, "-m") && strcmp(option, "-c"))
        {
            printf("Error: Invalid edit option '%s'.\n", option);
            printf("Use one of: -t, -a, -A, -y, -m, -c\n");
            return 1;
        }

        /* Open file to verify ID3 header */
        fp = fopen(filename, "rb");
        if (!fp)
        {
            perror("Error opening file");
            return 1;
        }

        /* Read header */
        if (fread(header, 1, 10, fp) != 10)
        {
            printf("Error: Could not read ID3 header.\n");
            fclose(fp);
            return 1;
        }

        /* Check ID3 */
        if (strncmp((char *)header, "ID3", 3) != 0)
        {
            printf("Error: No ID3 tag found in '%s'.\n", filename);
            fclose(fp);
            return 1;
        }

        /* Check version of ID3 tag */
        if (!(header[3] == 3 && header[4] == 0))
        {
            printf("Error: Unsupported ID3 version (expected 03 00).\n");
            fclose(fp);
            return 1;
        }

        fclose(fp);

        /* Call the edit function */
        edit_mp3((char *)option, (char *)new_text, (char *)filename);
    }

    return 0;
}
