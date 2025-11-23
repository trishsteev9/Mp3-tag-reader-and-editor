MP3 Tag Reader & Editor – README Description

The main.c file acts as the core controller for the MP3 Tag Reader and Editor project. It manages user input, validates commands, verifies MP3 file format, and coordinates all operations related to reading and modifying MP3 metadata.

The program supports three key operations:

1. Help (--help)

Displays a detailed list of all valid commands and their usage formats. This helps new users understand how to run the tool correctly.

2. View MP3 Tags (-v)

When the user selects the view option, the program calls view_mp3() to read and display all metadata stored in the MP3’s ID3v2.3 tag header.
It extracts and shows fields such as:

Title

Artist

Album

Year

Genre

Comment

This allows users to quickly inspect the embedded information inside an MP3 file.

3. Edit MP3 Tags (-e)

The edit option enables users to update specific metadata fields inside an MP3 file.
Using the edit_mp3() function, they can modify:

Title

Artist

Album

Year

Genre

Comment

The program locates the correct ID3 frame (like TIT2, TPE1, TALB, TYER, etc.) and safely rewrites the new data without corrupting the audio content.

Validation & Safety Checks

Before performing any operation, main.c ensures:

The correct number of command-line arguments is provided

The input file has a valid .mp3 extension

The file contains a proper ID3v2.3 header, necessary for reading or editing tags

Only when all checks pass does the program proceed with viewing or editing. This ensures stability and prevents unexpected errors or file damage.
