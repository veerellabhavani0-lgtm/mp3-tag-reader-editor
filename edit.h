#ifndef EDIT_H
#define EDIT_H
#include<stdio.h>
#include"types.h"

typedef struct _ToeditInfo
{
    char *edit_mp3_fname;
    FILE*fptr_edit_mp3_file;
    unsigned int e_size;
    char tag[5];
    char *src_file;
    long tag_data_pos;
    unsigned int tag_size;
    char tag_to_edit[5];
    char new_value[100];
    int flag;

    char *temp_mp3_fname;
    FILE *fptr_temp_mp3_file;
    char option[5];
    char buffer[100];
    uint argv_size;

} ToeditInfo;

/* read and validation with extension_for_edit*/
Status Read_and_validation_for_edit(char*argv[],int argc, ToeditInfo *Toedit );

/* Perform to edit*/
Status to_edit(ToeditInfo *Toedit);

/* Get File pointers for edit */
Status open_files_for_edit(ToeditInfo *Toedit);

/* check ID3 tag for edit */
Status check_ID3_tag_for_edit(ToeditInfo *Toedit);

/* check version for edit */
Status check_version_for_edit(ToeditInfo *Toedit);

/* call function for edit */
Status mp3_edit(ToeditInfo *Toedit,char *argv[]);

/* skip header for edit */
Status copy_header_for_edit(ToeditInfo *Toedit);

/* read tag for edit */
Status read_tag_for_edit(ToeditInfo *Toedit);

/* read the size */
Status read_size_for_edit(ToeditInfo *Toedit,char *argv[]);

/* read and replace */
Status read_and_replace(ToeditInfo *Toedit,char *argv[]);

/* copy data */
Status copy_data(ToeditInfo *Toedit,char *argv[]);

/*copy remain */
Status copy_remaining_data(ToeditInfo *Toedit);

/* set flag */
Status set_flag(ToeditInfo *Toedit,char *argv[]);

Status copy_temp_to_org(ToeditInfo *Toedit);

/* Convert little endian to big endian */
unsigned int little_to_big_endian(unsigned int value);

/* Convert integer to big endian bytes */
void int_to_big_endian_bytes(unsigned int value, unsigned char *buffer);

#endif