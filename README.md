                        MP3 TAG READER & EDITOR
                         PROJECT DOCUMENTATION

NAME             : V.BHAVANISANKAR
DATE             : 07/04/2025

SAMPLE INPUTS    :-----MP3 TAG READER & EDITOR MENU-----
                  1. View
                  2. Edit
                  3. Help
                  4. Exit
                  Enter the operation: 
                  Enter mp3 filename: 

SAMPLE OUTPUT:  ./a.out -v sample.mp3
                    ID3v2.3 detected
                    -----------------------VIEW DETAILS------------------------------

                    -----------------------------------------------------------------
                                    MP3 TAG READER & EDITOR
                    -----------------------------------------------------------------
                    TITLE           : Sunny Sunny - Yo Yo Honey Singh - [SongsPk.CC]
                    ARTIST          : Yo Yo Honey Singh - [SongsPk.CC]
                    ALBUM           : Yaariyan
                    YEAR            : 2013
                    GENRE           : Bollywood Music - [SongsPk.CC]
                    COMMENT         : eng
                    -----------------------------------------------------------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ hd sample.mp3 | head -20
                    00000000  49 44 33 03 00 00 00 10  13 19 54 49 54 32 00 00  |ID3.......TIT2..|
                    00000010  00 2f 00 00 00 53 75 6e  6e 79 20 53 75 6e 6e 79  |./...Sunny Sunny|
                    00000020  20 2d 20 59 6f 20 59 6f  20 48 6f 6e 65 79 20 53  | - Yo Yo Honey S|
                    00000030  69 6e 67 68 20 2d 20 5b  53 6f 6e 67 73 50 6b 2e  |ingh - [SongsPk.|
                    00000040  43 43 5d 54 50 45 31 00  00 00 21 00 00 00 59 6f  |CC]TPE1...!...Yo|
                    00000050  20 59 6f 20 48 6f 6e 65  79 20 53 69 6e 67 68 20  | Yo Honey Singh |
                    00000060  2d 20 5b 53 6f 6e 67 73  50 6b 2e 43 43 5d 54 41  |- [SongsPk.CC]TA|
                    00000070  4c 42 00 00 00 09 00 00  00 59 61 61 72 69 79 61  |LB.......Yaariya|
                    00000080  6e 54 59 45 52 00 00 00  05 00 00 00 32 30 31 33  |nTYER.......2013|
                    00000090  54 43 4f 4e 00 00 00 1f  00 00 00 42 6f 6c 6c 79  |TCON.......Bolly|
                    000000a0  77 6f 6f 64 20 4d 75 73  69 63 20 2d 20 5b 53 6f  |wood Music - [So|
                    000000b0  6e 67 73 50 6b 2e 43 43  5d 43 4f 4d 4d 00 00 00  |ngsPk.CC]COMM...|
                    000000c0  1f 00 00 00 65 6e 67 00  44 6f 77 6e 6c 6f 61 64  |....eng.Download|
                    000000d0  65 64 20 46 72 6f 6d 20  53 6f 6e 67 73 50 6b 2e  |ed From SongsPk.|
                    000000e0  43 43 41 50 49 43 00 00  11 a9 00 00 00 69 6d 61  |CCAPIC.......ima|
                    000000f0  67 65 2f 6a 70 65 67 00  00 6c 6f 67 6f 2e 6a 70  |ge/jpeg..logo.jp|
                    00000100  67 00 ff d8 ff e0 00 10  4a 46 49 46 00 01 01 01  |g.......JFIF....|
                    00000110  00 48 00 48 00 00 ff db  00 43 00 10 0b 0c 0e 0c  |.H.H.....C......|
                    00000120  0a 10 0e 0d 0e 12 11 10  13 18 28 1a 18 16 16 18  |..........(.....|
                    00000130  31 23 25 1d 28 3a 33 3d  3c 39 33 38 37 40 48 5c  |1#%.(:3=<9387@H\|
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -t TITLE NEW sample.mp3  

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE TITLE --------------------
                    TITLE : TITLE NEW
                    -----------------TITLE CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -a sid sample.mp3        

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE ARTIST --------------------
                    ARTIST : sid
                    -----------------ARTIST CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -A JERSEY sample.mp3     

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE ALBUM --------------------
                    ALBUM : JERSEY
                    -----------------ALBUM CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -y 2004 sample.mp3       

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE YEAR --------------------
                    YEAR : 2004
                    -----------------YEAR CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -g pop sample.mp3

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE GENRE --------------------
                    GENRE : pop
                    -----------------GENRE CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -e -c eng1 sample.mp3       

                    ------------------SELECT EDIT DETAILS--------------------

                    ------------------SELECT EDIT OPTION---------------------

                    ---------------------CHANGE THE COMMENT --------------------
                    COMMENT : eng1
                    -----------------COMMENT CHANGED SUCCESSFULLY---------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -v sample.mp3
                    ID3v2.3 detected
                    -----------------------VIEW DETAILS------------------------------

                    -----------------------------------------------------------------
                                    MP3 TAG READER & EDITOR
                    -----------------------------------------------------------------
                    TITLE           : TITLE NEW
                    ARTIST          : sid
                    ALBUM           : JERSEY
                    YEAR            : 2004
                    GENRE           : pop
                    COMMENT         : eng1
                    -----------------------------------------------------------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ ./a.out -v backup.mp3
                    ID3v2.3 detected
                    -----------------------VIEW DETAILS------------------------------

                    -----------------------------------------------------------------
                                    MP3 TAG READER & EDITOR
                    -----------------------------------------------------------------
                    TITLE           : Sunny Sunny - Yo Yo Honey Singh - [SongsPk.CC]
                    ARTIST          : Yo Yo Honey Singh - [SongsPk.CC]
                    ALBUM           : Yaariyan
                    YEAR            : 2013
                    GENRE           : Bollywood Music - [SongsPk.CC]
                    COMMENT         : eng
                    -----------------------------------------------------------------
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ hd sample.mp3 | head -20
                    00000000  49 44 33 03 00 00 00 10  13 19 54 49 54 32 00 00  |ID3.......TIT2..|
                    00000010  00 0a 00 00 00 54 49 54  4c 45 20 4e 45 57 54 50  |.....TITLE NEWTP|
                    00000020  45 31 00 00 00 04 00 00  00 73 69 64 54 41 4c 42  |E1.......sidTALB|
                    00000030  00 00 00 07 00 00 00 4a  45 52 53 45 59 54 59 45  |.......JERSEYTYE|
                    00000040  52 00 00 00 05 00 00 00  32 30 30 34 54 43 4f 4e  |R.......2004TCON|
                    00000050  00 00 00 04 00 00 00 70  6f 70 43 4f 4d 4d 00 00  |.......popCOMM..|
                    00000060  00 05 00 00 00 65 6e 67  31 41 50 49 43 00 00 11  |.....eng1APIC...|
                    00000070  a9 00 00 00 69 6d 61 67  65 2f 6a 70 65 67 00 00  |....image/jpeg..|
                    00000080  6c 6f 67 6f 2e 6a 70 67  00 ff d8 ff e0 00 10 4a  |logo.jpg.......J|
                    00000090  46 49 46 00 01 01 01 00  48 00 48 00 00 ff db 00  |FIF.....H.H.....|
                    000000a0  43 00 10 0b 0c 0e 0c 0a  10 0e 0d 0e 12 11 10 13  |C...............|
                    000000b0  18 28 1a 18 16 16 18 31  23 25 1d 28 3a 33 3d 3c  |.(.....1#%.(:3=<|
                    000000c0  39 33 38 37 40 48 5c 4e  40 44 57 45 37 38 50 6d  |9387@H\N@DWE78Pm|
                    000000d0  51 57 5f 62 67 68 67 3e  4d 71 79 70 64 78 5c 65  |QW_bghg>Mqypdx\e|
                    000000e0  67 63 ff db 00 43 01 11  12 12 18 15 18 2f 1a 1a  |gc...C......./..|
                    000000f0  2f 63 42 38 42 63 63 63  63 63 63 63 63 63 63 63  |/cB8Bccccccccccc|
                    00000100  63 63 63 63 63 63 63 63  63 63 63 63 63 63 63 63  |cccccccccccccccc|
                    *
                    00000120  63 63 63 63 63 63 63 ff  c0 00 11 08 00 96 00 96  |ccccccc.........|
                    00000130  03 01 22 00 02 11 01 03  11 01 ff c4 00 1f 00 00  |..".............|
                    bhavanisankar@DESKTOP-VQHSNOJ:/mnt/c/Users/LENOVO/OneDrive/Desktop/C_PROJECTS/MP3_tag reader&editor$ hd backup.mp3 | head -20
                    00000000  49 44 33 03 00 00 00 10  13 19 54 49 54 32 00 00  |ID3.......TIT2..|
                    00000010  00 2f 00 00 00 53 75 6e  6e 79 20 53 75 6e 6e 79  |./...Sunny Sunny|
                    00000020  20 2d 20 59 6f 20 59 6f  20 48 6f 6e 65 79 20 53  | - Yo Yo Honey S|
                    00000030  69 6e 67 68 20 2d 20 5b  53 6f 6e 67 73 50 6b 2e  |ingh - [SongsPk.|
                    00000040  43 43 5d 54 50 45 31 00  00 00 21 00 00 00 59 6f  |CC]TPE1...!...Yo|
                    00000050  20 59 6f 20 48 6f 6e 65  79 20 53 69 6e 67 68 20  | Yo Honey Singh |
                    00000060  2d 20 5b 53 6f 6e 67 73  50 6b 2e 43 43 5d 54 41  |- [SongsPk.CC]TA|
                    00000070  4c 42 00 00 00 09 00 00  00 59 61 61 72 69 79 61  |LB.......Yaariya|
                    00000080  6e 54 59 45 52 00 00 00  05 00 00 00 32 30 31 33  |nTYER.......2013|
                    00000090  54 43 4f 4e 00 00 00 1f  00 00 00 42 6f 6c 6c 79  |TCON.......Bolly|
                    000000a0  77 6f 6f 64 20 4d 75 73  69 63 20 2d 20 5b 53 6f  |wood Music - [So|
                    000000b0  6e 67 73 50 6b 2e 43 43  5d 43 4f 4d 4d 00 00 00  |ngsPk.CC]COMM...|
                    000000c0  1f 00 00 00 65 6e 67 00  44 6f 77 6e 6c 6f 61 64  |....eng.Download|
                    000000d0  65 64 20 46 72 6f 6d 20  53 6f 6e 67 73 50 6b 2e  |ed From SongsPk.|
                    000000e0  43 43 41 50 49 43 00 00  11 a9 00 00 00 69 6d 61  |CCAPIC.......ima|
                    000000f0  67 65 2f 6a 70 65 67 00  00 6c 6f 67 6f 2e 6a 70  |ge/jpeg..logo.jp|
                    00000100  67 00 ff d8 ff e0 00 10  4a 46 49 46 00 01 01 01  |g.......JFIF....|
                    00000110  00 48 00 48 00 00 ff db  00 43 00 10 0b 0c 0e 0c  |.H.H.....C......|
                    00000120  0a 10 0e 0d 0e 12 11 10  13 18 28 1a 18 16 16 18  |..........(.....|
                    00000130  31 23 25 1d 28 3a 33 3d  3c 39 33 38 37 40 48 5c  |1#%.(:3=<9387@H\|

1. PROJECT OVERVIEW:
The MP3 Tag Reader & Editor is a C based application that reads, displays, and
modifies ID3v2.3 tags in MP3 files. It demonstrates binary file processing,
data structure manipulation, and cross platform compatibility.

2. KEY FEATURES:
View MP3 metadata (Title, Artist, Album, Year, Genre, Comment)
Edit MP3 tags with safe file modification
ID3v2.3 tag format support
Interactive menu interface
Hexadecimal dump debugging
Cross platform endian conversion
Comprehensive error handling

3. PROJECT ARCHITECTURE:
MAIN MODULE (main.c)
Entry point and menu system
User interface orchestration
Input validation

VIEW MODULE (view.c / view.h)
ID3 tag reading and display
Binary file parsing
Hex dump utilities
Tag content formatting

EDIT MODULE (edit.c / edit.h)
ID3 tag modification
Safe file editing with temp files
Endian conversion utilities
Backup and recovery

TYPE DEFINITIONS (types.h)
Core data structures
Status codes and enums
Platform independent types

4. ID3V2.3 TECHNICAL SPECIFICATIONS:

HEADER STRUCTURE (10 bytes)
Bytes 0 2: "ID3" identifier
Byte 3: Version (0x03 for v2.3)
Byte 4: Revision
Byte 5: Flags
Bytes 6 9: Tag size (synchsafe integer)

SYNCHSAFE INTEGER FORMAT
Synchsafe integers use 7 bits per byte (MSB always 0):
size = ((byte6 & 0x7F) << 21) |
       ((byte7 & 0x7F) << 14) |
       ((byte8 & 0x7F) << 7)  |
       (byte9 & 0x7F)

FRAME STRUCTURE
Frame ID: 4 bytes (e.g., "TIT2", "TPE1")
Frame Size: 4 bytes (big endian)
Frame Flags: 2 bytes
Frame Data: Variable length

SUPPORTED FRAME TYPES
TIT2: Title/Song name
TPE1: Lead artist/Performer
TALB: Album/Movie title
TYER: Year/Recording date
TCON: Content type/Genre
COMM: Comments

5. DATA STRUCTURES:
TOVIEWINFO STRUCTURE
typedef struct _Toview
{
    char *mp3_fname;              // Legacy filename pointer
    FILE *fptr_mp3_file;          // MP3 file handle
    char frame_id[5];              // Current frame identifier
    unsigned int size;            // Current frame size
    char *view_mp3_fname;         // View filename
    uint loop;                    // Frame processing counter
} ToviewInfo;

TOEDITINFO STRUCTURE
typedef struct _ToeditInfo
{
    char *edit_mp3_fname;          // Legacy filename pointer
    FILE*fptr_edit_mp3_file;       // Source file handle
    unsigned int e_size;           // Current frame size
    char tag[5];                   // Temporary tag buffer
    char *src_file;                // Source filename
    long tag_data_pos;             // Tag data position
    unsigned int tag_size;         // Tag frame size
    char tag_to_edit[5];           // Target frame ID
    char new_value[100];           // New tag value
    int flag;                      // Edit operation flag
    char *temp_mp3_fname;          // Legacy temp filename
    FILE *fptr_temp_mp3_file;      // Temporary file handle
    char option[5];                // Command option buffer
    char buffer[100];              // General buffer
    uint argv_size;                // Argument size
} ToeditInfo;

ENUMERATIONS
typedef enum
{
    success,    // Operation completed
    failure     // Operation failed
} Status;

typedef enum
{
    view_mp3,           // View MP3 tags
    edit_mp3,           // Edit MP3 tags
    helpmenu,           // Show help
    Invalid_operator    // Invalid operation
} OperationType;

6. ALGORITHMS:
BINARY FILE PROCESSING
File positioning with fseek() and ftell()
Binary data reading with fread()
Buffer management and validation
Frame by frame processing

SAFE EDITING ALGORITHM
1. Validation: Check file, ID3 tag, version
2. Backup: Create temporary file
3. Modification: Process frames, edit target
4. Completion: Copy audio data, replace file

ENDIAN CONVERSION
MP3 uses big endian, systems may use little endian:
unsigned int little_to_big_endian(unsigned int value)
{
    return ((value & 0xFF) << 24) |           // LSB to MSB
           ((value & 0xFF00) << 8) |          // Second to third
           ((value & 0xFF0000) >> 8) |        // Third to second
           ((value & 0xFF000000) >> 24);      // MSB to LSB
}

7. COMPILATION:
Windows Command Prompt:
cd "c:\Users\LENOVO\OneDrive\Desktop\C_PROJECTS\MP3_tag reader&editor"
gcc -o mp3_editor main.c edit.c view.c

Windows PowerShell:
cd "c:\Users\LENOVO\OneDrive\Desktop\C_PROJECTS\MP3_tag reader&editor"
gcc -o mp3_editor main.c edit.c view.c

8. USAGE INSTRUCTIONS:
1. Run: mp3_editor.exe
2. Main Menu:
   1: View MP3 tags
   2: Edit MP3 tags
   3: Help
   4: Exit

3. View Operation:
   Select option 1
   Enter MP3 filename (e.g., song.mp3)
   View tag information

4. Edit Operation:
   Select option 2
   Enter flag (-t/-a/-A/-y/-g/-c)
   Enter new value
   Enter MP3 filename
   Confirm completion

EDIT FLAG REFERENCE
t : Edit Title (TIT2 frame)
a : Edit Artist (TPE1 frame)
A : Edit Album (TALB frame)
y : Edit Year (TYER frame)
g : Edit Genre (TCON frame)
c : Edit Comment (COMM frame)

9. ERROR HANDLING:
VALIDATION APPROACHES
Input validation (file extension, arguments)
File validation (existence, ID3 presence)
Data validation (frame size, buffer limits)

ERROR RECOVERY
Graceful degradation on non critical errors
Meaningful error messages
Proper resource cleanup

10. EDUCATIONAL VALUE:
PROGRAMMING CONCEPTS
Binary file I/O and manipulation
Data structure design and management
Algorithm implementation
Cross platform programming
Error handling strategies
Modular software design

LEARNING OUTCOMES
MP3 file format understanding
ID3 tag specifications
Binary data parsing techniques
Safe file modification methods
Professional development practices
