#ifndef VIEW_H
#define VIEW_H

#include "types.h" // Contains user defined types

typedef struct _Toview
{
    /* mp3 file */
    char *mp3_fname;
    FILE *fptr_mp3_file;

    char frame_id[5];
    unsigned int size;
    char *view_mp3_fname;
    uint loop;

    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char genre[50];
    char comment[100];

} ToviewInfo;

OperationType check_operation_type(char *argv[]);
/* read and validation with extension */
Status read_and_validate(char *argv[], ToviewInfo *Toview );

/* Perform to view */
Status to_view(ToviewInfo *Toview);

/* Get File pointers */
Status open_files(ToviewInfo *Toview);

Status open_files_for_view(ToviewInfo *Toview);

/* check ID3 tag */
Status check_ID3_tag(ToviewInfo *Toview);

/* check version  */
Status check_version(ToviewInfo *Toview);

/* call function for view */
Status mp3_view(ToviewInfo *Toview);

/* skip header */
Status skip_header(ToviewInfo *Toview);

/* read the tag */
Status read_size(ToviewInfo *Toview);

/* read the contents */
Status Read_contents(ToviewInfo *Toview);


#endif