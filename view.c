#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "view.h"

/* Supported ID3 tags */
char *ID3_tags[] = {
    "TIT2","TPE1","TALB","TYER","TCON","COMM"
};

/* Validate MP3 file */
Status read_and_validate(char *argv[], ToviewInfo *Toview)
{
    char *ext = strrchr(argv[2], '.');

    if(ext == NULL || strcmp(ext, ".mp3") != 0)
    {
        printf("Error: Not an MP3 file\n");
        return failure;
    }

    Toview->view_mp3_fname = argv[2];
    return success;

}

/* Perform view */
Status to_view(ToviewInfo *Toview)
{  
    //Opening file
    if(open_files_for_view(Toview) == failure)
        return failure;

    //Checking ID3 tag
    if(check_ID3_tag(Toview) == failure)
        return failure;

    //Checking version
    if(check_version(Toview) == failure)
        return failure;

    //Viewing MP3 file
    if(mp3_view(Toview) == failure)
        return failure;

    fclose(Toview->fptr_mp3_file);  // important
    return success;
}

/* Open file */
Status open_files_for_view(ToviewInfo *Toview)
{
    //Opening file
    Toview->fptr_mp3_file = fopen(Toview->view_mp3_fname, "rb");
    //Checking if file is opened
    if(Toview->fptr_mp3_file == NULL)
    {
        printf("Error: Unable to open file\n");
        return failure;
    }

    return success;
}

/* Check ID3 tag */
Status check_ID3_tag(ToviewInfo *Toview)
{   
    //Reading header
    unsigned char header[10];
    //Moving to beginning of file
    rewind(Toview->fptr_mp3_file);
    //Reading 10 bytes
    if(fread(header, 1, 10, Toview->fptr_mp3_file) != 10)
        return failure;
    //Checking if ID3 tag is present
    if(strncmp((char*)header, "ID3", 3) != 0)
    {
        printf("Error: ID3 TAG not found\n");
        return failure;
    }
    //Checking if version is 3 or 4
    if(header[3] != 3 && header[3] != 4)
    {
        printf("Unsupported ID3 version\n");
        return failure;
    }
    //Returning success
    return success;
}

/* Check version */
Status check_version(ToviewInfo *Toview)
{
    unsigned char header[10];

    //Moving to beginning of file
    rewind(Toview->fptr_mp3_file);
    //Reading 10 bytes
    if(fread(header, 1, 10, Toview->fptr_mp3_file) != 10)
    {
        printf("Error: Unable to read header\n");
        return failure;
    }
    //Checking version
    if(header[3] == 3)
    {
        printf("ID3v2.3 detected\n");
    }
    else
    {
        printf("Error: Unsupported ID3 version\n");
        return failure;
    }

    //Returning success
    return success;
}

/* Main view logic */
Status mp3_view(ToviewInfo *Toview)
{
    //printf("----------MP3 TAG DETAILS----------\n");
    //printf("-----------------------------------\n");

    unsigned char header[10];

    //Moving to beginning of file
    fseek(Toview->fptr_mp3_file, 0, SEEK_SET);

    //Reading 10 bytes
    if(fread(header, 1, 10, Toview->fptr_mp3_file) != 10)
        return failure;

    /* Synchsafe size */
    long tag_size = ((header[6] & 0x7F) << 21) |
                    ((header[7] & 0x7F) << 14) |
                    ((header[8] & 0x7F) << 7)  |
                    (header[9] & 0x7F);
  
    //Moving to position after header
    fseek(Toview->fptr_mp3_file, 10, SEEK_SET);

    long tag_end = 10 + tag_size;
    //Looping through tags
    while(ftell(Toview->fptr_mp3_file) < tag_end)
    {   
        //Saving current position
        long prev = ftell(Toview->fptr_mp3_file);

        if(read_size(Toview) == failure)
            break;

        if(Read_contents(Toview) == failure)
            break;

        if(ftell(Toview->fptr_mp3_file) <= prev)
            break;  // safety
    }

    //printf("-----------------------------------\n");

    return success;
}
/* skip header */
Status skip_header(ToviewInfo *Toview){
    
      fseek(Toview->fptr_mp3_file, 10, SEEK_SET);
      return success;
}
/* Read frame header */
Status read_size(ToviewInfo *Toview)
{
    unsigned char data[4];

    //Reading frame ID
    if(fread(Toview->frame_id, 1, 4, Toview->fptr_mp3_file) != 4)
        return failure;
    //Null terminating string
    Toview->frame_id[4] = '\0';

    if(Toview->frame_id[0] == 0)
        return failure;
    //Reading frame size
    if(fread(data, 1, 4, Toview->fptr_mp3_file) != 4)
        return failure;
    //Converting size to unsigned int
    Toview->size = (data[0] << 24) |
                   (data[1] << 16) |
                   (data[2] << 8)  |
                   (data[3]);
    if (Toview->size <= 0)
        return failure;

    unsigned char flags[2];
    //Reading flags
    if(fread(flags, 1, 2, Toview->fptr_mp3_file) != 2)
        return failure;

    return success;
}

/* Read frame content */
Status Read_contents(ToviewInfo *Toview)
{
    // Allocate dynamically (safe)
    unsigned char *buffer = malloc(Toview->size + 1);
    if (buffer == NULL)
        return failure;

    if (fread(buffer, 1, Toview->size, Toview->fptr_mp3_file) != Toview->size)
    {
        free(buffer);
        return failure;
    }

    buffer[Toview->size] = '\0';

    // Skip encoding byte
    char *text = (char *)(buffer + 1);

    if (strcmp(Toview->frame_id, "TIT2") == 0)
        strcpy(Toview->title, text);

    else if (strcmp(Toview->frame_id, "TPE1") == 0)
        strcpy(Toview->artist, text);

    else if (strcmp(Toview->frame_id, "TALB") == 0)
        strcpy(Toview->album, text);

    else if (strcmp(Toview->frame_id, "TYER") == 0)
        strcpy(Toview->year, text);

    else if (strcmp(Toview->frame_id, "TCON") == 0)
        strcpy(Toview->genre, text);

    else if (strcmp(Toview->frame_id, "COMM") == 0)
    {
        // Fallback: assume no short description, comment starts at buffer+4
        strcpy(Toview->comment, text);
        
    }

    free(buffer);
    return success;
}


