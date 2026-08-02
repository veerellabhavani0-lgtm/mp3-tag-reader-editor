#include<stdio.h>
#include"types.h"
#include"edit.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

/* Validate MP3 file for edit */
Status Read_and_validation_for_edit(char *argv[],int argc, ToeditInfo *Toedit)
{   
    //Checking the argv is null or not
    if (argv == NULL)
        return failure;

    // Check if we have minimum 5 arguments: ./a.out -e flag value filename.mp3
    if (argc < 5)
        return failure;

    // Validate second argument is "-e"
    if (strcmp(argv[1], "-e") != 0)
        return failure;

    // Validate third argument is a valid flag
    if (strcmp(argv[2], "-t") != 0 && strcmp(argv[2], "-a") != 0 && 
        strcmp(argv[2], "-A") != 0 && strcmp(argv[2], "-y") != 0 && 
        strcmp(argv[2], "-g") != 0 && strcmp(argv[2], "-c") != 0)
        return failure;

    // Check if fourth argument (value) exists and is not empty
    if(strlen(argv[3]) == 0)
        return failure;

    if (set_flag(Toedit, argv) == failure)
        return failure;

    char tag[100] = "";
    for (int i = 3; i < argc - 1; i++)
    {
        strcat(tag, argv[i]);
        if (i != argc - 2)
            strcat(tag, " ");
    }
    strcpy(Toedit->new_value, tag);

    // Validate fifth argument has .mp3 extension
    char *ext = strrchr(argv[argc-1], '.');
    if (ext == NULL || strcmp(ext, ".mp3") != 0)
        return failure;

    // Set the source filename
    Toedit->src_file = argv[argc-1];
    
    return success;
}

/* Perform edit */
Status to_edit(ToeditInfo *Toedit)
{   
    // Create backup ONLY ONCE - check if backup already exists
    FILE *bak = fopen("backup.mp3", "rb");
    if (bak != NULL)
    {
        fclose(bak);
        // Backup already exists, don't overwrite
    }
    else
    {
        // Create backup only first time
        FILE *orig = fopen(Toedit->src_file, "rb");
        if (orig == NULL) return failure;
        
        bak = fopen("backup.mp3", "wb");
        if (bak == NULL) {
            fclose(orig);
            return failure;
        }

        // Copy original data exactly to backup
        char buffer[1024];
        size_t bytes;
        while ((bytes = fread(buffer, 1, sizeof(buffer), orig)) > 0) {
            if (fwrite(buffer, 1, bytes, bak) != bytes) {
                fclose(orig); fclose(bak);
                return failure;
            }
        }
        fclose(orig);
        fclose(bak);
    }
    
    //Open files for edit 
    if(open_files_for_edit(Toedit) == failure)
        return failure;
    
    //Check ID3 Tag for edit
    if(check_ID3_tag_for_edit(Toedit) == failure)
        return failure;

    if(check_version_for_edit(Toedit) == failure)
        return failure;
    
    //Check mp3 for edit
    char *edit_argv[3];
    edit_argv[0] = Toedit->tag_to_edit;
    edit_argv[1] = Toedit->new_value;
    edit_argv[2] = NULL;
    
    if(mp3_edit(Toedit, edit_argv) == failure)
        return failure;
    
    //Replace original with edited temp file
    fclose(Toedit->fptr_edit_mp3_file);
    fclose(Toedit->fptr_temp_mp3_file);

    if (rename("temp_edit.mp3", Toedit->src_file) != 0)
    {
        printf("Error: Rename failed\n");
        return failure;
    }
    
    return success;
}



/* Open files */
Status open_files_for_edit(ToeditInfo *Toedit)
{
    //Open source file
    Toedit->fptr_edit_mp3_file = fopen(Toedit->src_file, "rb");
    
    //Check if file is opened or not
    if(Toedit->fptr_edit_mp3_file == NULL)
    {   
        //Print error message
        printf("Error: Unable to open source file\n");
        //Its not opened so return failure
        return failure;
    }
    //Open temp file
    Toedit->fptr_temp_mp3_file = fopen("temp_edit.mp3", "wb");
    
    //Check if file is opened or not
    if(Toedit->fptr_temp_mp3_file == NULL)
    {
        printf("Error: Unable to create temp file\n");
        //Close source file
        fclose(Toedit->fptr_edit_mp3_file);
        //Its not opened so return failure
        return failure;
    }

    return success;
}

/* Check ID3 tag */
Status check_ID3_tag_for_edit(ToeditInfo *Toedit)
{
    unsigned char header[10];
    //Rewind to start of file
    rewind(Toedit->fptr_edit_mp3_file);
   
    //Read header
    if(fread(header,1,10,Toedit->fptr_edit_mp3_file)!=10)
        return failure;

    //Check if ID3 tag is present
    if(memcmp(header,"ID3",3)!=0)
    {
        printf("Error: ID3 TAG not found\n");
        //Tag not found means return failure
        return failure;
    }
   //Tag found means return success
    return success;
}

/* Check version */
Status check_version_for_edit(ToeditInfo *Toedit)
{
    unsigned char version;

    //Seek to version position
    fseek(Toedit->fptr_edit_mp3_file, 3, SEEK_SET);

    //Read version
    if(fread(&version,1,1,Toedit->fptr_edit_mp3_file)!=1)
        return failure;

    //Check if version is ID3v2.3
    if(version != 3)
    {
        printf("Error: Only ID3v2.3 supported\n");
        //Version is not 3 so return failure
        return failure;
    }
    //Version is 3 so return success
    return success;
}

/* Read tag for edit */
Status read_tag_for_edit(ToeditInfo *Toedit)
{
    char frame_id[5];
    unsigned char size_buffer[4];
    unsigned int size;

    fseek(Toedit->fptr_edit_mp3_file, 10, SEEK_SET);

    while (!feof(Toedit->fptr_edit_mp3_file))
    {
        if (fread(frame_id, 1, 4, Toedit->fptr_edit_mp3_file) != 4)
            return failure;

        frame_id[4] = '\0';

        // Padding check
        if (frame_id[0] == 0)
            break;

        if (fread(size_buffer, 1, 4, Toedit->fptr_edit_mp3_file) != 4)
            return failure;

        // Correct endian conversion
        size = (size_buffer[0] << 24) |
               (size_buffer[1] << 16) |
               (size_buffer[2] << 8)  |
               size_buffer[3];

        fseek(Toedit->fptr_edit_mp3_file, 2, SEEK_CUR);

        if (strcmp(frame_id, Toedit->tag_to_edit) == 0)
        {
            Toedit->tag_size = size;
            Toedit->tag_data_pos = ftell(Toedit->fptr_edit_mp3_file);
            return success;
        }

        fseek(Toedit->fptr_edit_mp3_file, size, SEEK_CUR);
    }

    return failure;
}
/* Main edit logic */
Status mp3_edit(ToeditInfo *Toedit, char *argv[])
{   
    //Copy header
    if(copy_header_for_edit(Toedit) == failure)
        return failure;

    //Read tag
    if(read_tag_for_edit(Toedit) == failure)
        return failure;

    //Seek to start of tags
    fseek(Toedit->fptr_edit_mp3_file, 10, SEEK_SET);

     while (!feof(Toedit->fptr_edit_mp3_file))
    {
        if (copy_data(Toedit, argv) == failure)
            break;
    }

    //Copy remaining data for edit
    copy_remaining_data(Toedit);
    return success;
}

/* Copy header */
Status copy_header_for_edit(ToeditInfo *Toedit)
{
    char buffer[10];
    //Rewind to start
    rewind(Toedit->fptr_edit_mp3_file);

    //Read header
    if(fread(buffer,1,10,Toedit->fptr_edit_mp3_file)!=10)
        return failure;

    //Write header
    if(fwrite(buffer,1,10,Toedit->fptr_temp_mp3_file)!=10)
        return failure;
    //If its successful
    return success;
}

/* Read size for edit */
Status read_size_for_edit(ToeditInfo *Toedit,char *argv[])
{
    unsigned char size_buffer[4];
    //Read size for 
    if(fread(size_buffer,1,4,Toedit->fptr_edit_mp3_file)!=4){
        return failure;
    }
    //return success
    return success;
}


/* Read and replace */
Status read_and_replace(ToeditInfo *Toedit, char *argv[])
{
    fseek(Toedit->fptr_edit_mp3_file, Toedit->tag_data_pos, SEEK_SET);

    char encoding;
    fread(&encoding, 1, 1, Toedit->fptr_edit_mp3_file);

    int new_size = strlen(Toedit->new_value) + 1;

    unsigned char size_buffer[4] = {
        (new_size >> 24) & 0xFF,
        (new_size >> 16) & 0xFF,
        (new_size >> 8) & 0xFF,
        new_size & 0xFF
    };

    fwrite(size_buffer, 1, 4, Toedit->fptr_temp_mp3_file);

    unsigned char flags[2] = {0};
    fwrite(flags, 1, 2, Toedit->fptr_temp_mp3_file);

    unsigned char new_encoding = 0;
    fwrite(&new_encoding, 1, 1, Toedit->fptr_temp_mp3_file);

    fwrite(Toedit->new_value, 1, strlen(Toedit->new_value),
           Toedit->fptr_temp_mp3_file);

    //correct skip
    fseek(Toedit->fptr_edit_mp3_file, Toedit->e_size, SEEK_CUR);

    return success;
}

/* Copy frame data */
Status copy_data(ToeditInfo *Toedit, char *argv[])
{
    char frame_id[5];
    unsigned char size_buffer[4], flags[2];
    unsigned int size;

    if (fread(frame_id, 1, 4, Toedit->fptr_edit_mp3_file) != 4)
        return failure;

    frame_id[4] = '\0';

    if (frame_id[0] == 0)
        return failure;

    if (fread(size_buffer, 1, 4, Toedit->fptr_edit_mp3_file) != 4)
        return failure;

    // FIXED endian
    size = (size_buffer[0] << 24) |
           (size_buffer[1] << 16) |
           (size_buffer[2] << 8)  |
           size_buffer[3];

    Toedit->e_size = size;

    if (fread(flags, 1, 2, Toedit->fptr_edit_mp3_file) != 2)
        return failure;

    fwrite(frame_id, 1, 4, Toedit->fptr_temp_mp3_file);

    if (strcmp(frame_id, Toedit->tag_to_edit) == 0)
    {
        int new_size = strlen(Toedit->new_value) + 1;

        unsigned char new_size_buf[4] = {
            (new_size >> 24) & 0xFF,
            (new_size >> 16) & 0xFF,
            (new_size >> 8) & 0xFF,
            new_size & 0xFF
        };

        fwrite(new_size_buf, 1, 4, Toedit->fptr_temp_mp3_file);
        fwrite(flags, 1, 2, Toedit->fptr_temp_mp3_file);

        unsigned char encoding = 0;
        fwrite(&encoding, 1, 1, Toedit->fptr_temp_mp3_file);

        fwrite(Toedit->new_value, 1, strlen(Toedit->new_value),
               Toedit->fptr_temp_mp3_file);

        fseek(Toedit->fptr_edit_mp3_file, size, SEEK_CUR);
    }
    else
    {
        fwrite(size_buffer, 1, 4, Toedit->fptr_temp_mp3_file);
        fwrite(flags, 1, 2, Toedit->fptr_temp_mp3_file);

        char buffer[1024];
        unsigned int remaining = size;

        while (remaining > 0)
        {
            int chunk = remaining > 1024 ? 1024 : remaining;

            int bytes = fread(buffer, 1, chunk, Toedit->fptr_edit_mp3_file);
            if (bytes <= 0)
                break;

            fwrite(buffer, 1, bytes, Toedit->fptr_temp_mp3_file);
            remaining -= bytes;
        }
    }

    return success;
}

/* Read size for edit without modify */
Status read_size_for_edit_without_modify(ToeditInfo *Toedit)
{
    unsigned char size_buffer[4];
    
    if(fread(size_buffer,1,4,Toedit->fptr_edit_mp3_file)!=4)
        return failure;
    
    //Convert size to big endian using function
    Toedit->e_size = little_to_big_endian(*(unsigned int*)size_buffer);
    
    //Write size
    fwrite(size_buffer,1,4,Toedit->fptr_temp_mp3_file);
    
    return success;
}

/* Read and replace without modify */
Status read_and_replace_without_modify(ToeditInfo *Toedit)
{   
    unsigned char flags[2]; 
    if(fread(flags,1,2,Toedit->fptr_edit_mp3_file)!=2) 
        return failure; 
    fwrite(flags,1,2,Toedit->fptr_temp_mp3_file); 
    
    unsigned char buffer[1024];
    unsigned int remaining = Toedit->e_size;
    while (remaining > 0) {
        unsigned int to_read = (remaining > 1024) ? 1024 : remaining;
        int bytes_read = fread(buffer, 1, to_read, Toedit->fptr_edit_mp3_file);
        if (bytes_read <= 0) break;
        fwrite(buffer, 1, bytes_read, Toedit->fptr_temp_mp3_file);
        remaining -= bytes_read;
    }
    return success; 
}

/* Convert little endian to big endian */
unsigned int little_to_big_endian( unsigned int value)
{
    unsigned int b0 = (value & 0x000000FF) << 24;
     unsigned int b1 = (value & 0x0000FF00) << 8;
     unsigned int b2 = (value & 0x00FF0000) >> 8;
     unsigned int b3 = (value & 0xFF000000) >> 24;

    return b0 | b1 | b2 | b3;
}

/* Convert integer to big endian bytes */
void int_to_big_endian_bytes(unsigned int value, unsigned char *buffer)
{
    buffer[0] = (value >> 24) & 0xFF;  // MSB
    buffer[1] = (value >> 16) & 0xFF;
    buffer[2] = (value >> 8) & 0xFF;
    buffer[3] = value & 0xFF;          // LSB
}

/* Copy remaining MP3 audio */
Status copy_remaining_data(ToeditInfo *Toedit)
{
    char ch;

    while(fread(&ch,1,1,Toedit->fptr_edit_mp3_file) == 1)
    {
        fwrite(&ch,1,1,Toedit->fptr_temp_mp3_file);
    }

    return success;
}

/* Set flag */
Status set_flag(ToeditInfo *Toedit, char *argv[])
{
    if(strcmp(argv[2], "-t") == 0)
        strcpy(Toedit->tag_to_edit, "TIT2");

    else if(strcmp(argv[2], "-a") == 0)
        strcpy(Toedit->tag_to_edit, "TPE1");

    else if(strcmp(argv[2], "-A") == 0)
        strcpy(Toedit->tag_to_edit, "TALB");

    else if(strcmp(argv[2], "-y") == 0)
        strcpy(Toedit->tag_to_edit, "TYER");

    else if(strcmp(argv[2], "-g") == 0)
        strcpy(Toedit->tag_to_edit, "TCON");

    else if(strcmp(argv[2], "-c") == 0)
        strcpy(Toedit->tag_to_edit, "COMM");

    else
        return failure;

    // store new value
    //strcpy(Toedit->new_value, argv[3]);

    return success;
}

/* Replace original file - backup already created at beginning */
Status copy_temp_to_org(ToeditInfo *Toedit)
{   
    // Close files first
    fclose(Toedit->fptr_edit_mp3_file);
    fclose(Toedit->fptr_temp_mp3_file);

    //Replace original with edited temp file - safer approach
    if (remove(Toedit->src_file) != 0)
    {
        printf("Error: Cannot remove original file\n");
        return failure;
    }
    
    if (rename("temp_edit.mp3", Toedit->src_file) != 0)
    {
        printf("Error: Rename failed\n");
        return failure;
    }

    return success;
}

/* Year validation */
int year_validation(char *str)
{
    //Checking the length of string
    if(strlen(str) != 4)
        return 0;

    for(int i = 0; i < 4; i++)
    {
        //Checking digit is valid or not
        if(!isdigit(str[i]))
            return 0;
    }

    return 1;
}
