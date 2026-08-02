#include<stdio.h>
#include<string.h>
#include"view.h"
#include"edit.h"


int main(int argc,char *argv[])
{
    ToviewInfo Toview;  
    memset(&Toview, 0, sizeof(Toview));           // Structure for view operations
    ToeditInfo Toedit; 
    memset(&Toedit, 0, sizeof(Toedit));           // Structure for edit operations
    int ret = check_operation_type(argv);
   
    if(argc<2){
        ret = Invalid_operator;
    }
    if(ret == Invalid_operator)
    {
        printf("---------------------------------------------------------------------------\n");
        printf("ERROR: ./a.out : INVALID ARGUMNENTS\n");
        printf("USAGE:\n");
        printf("To view please pass like: ./a.out -v sample.mp3\n");
        printf("To edit please pass like: ./a.out -e -t/-a/-A/-y/-g/-c New Title sample.mp3\n");
        printf("To get help please like : ./a.out --help\n");
        printf("---------------------------------------------------------------------------\n");
    }

    if(ret == helpmenu){
        printf("---------------HELP MENU---------------\n");
        printf("1. -v -> to view mp3 file contents\n");
        printf("2. -e -> to edit mp3 file contents\n");
        printf("\t\t2.1 -t -> to edit song title\n");
        printf("\t\t2.2 -a -> to edit artist name\n");
        printf("\t\t2.3 -A -> to edit album name\n");
        printf("\t\t2.4 -y -> to edit year\n");
        printf("\t\t2.5 -g -> to edit genre\n");
        printf("\t\t2.6 -c -> to edit comment\n");
        printf("---------------------------------------\n");
    }
    if(ret == view_mp3){
        if(argc == 3){
            if(read_and_validate(argv,&Toview)== success){
                if(to_view(&Toview) == success){
                printf("-----------------------VIEW DETAILS------------------------------\n");
                printf("\n-----------------------------------------------------------------\n");
                printf("\t\t  MP3 TAG READER & EDITOR\n");
                printf("-----------------------------------------------------------------\n");
                printf("TITLE           : %s\n", Toview.title);
                printf("ARTIST          : %s\n", Toview.artist);
                printf("ALBUM           : %s\n", Toview.album);
                printf("YEAR            : %s\n", Toview.year);
                printf("GENRE           : %s\n", Toview.genre);
                printf("COMMENT         : %s\n", Toview.comment);
                printf("-----------------------------------------------------------------\n");
            }
            }
            else{
                printf("ERROR: Failed to view MP3 file\n");
            }
        }
        else{
            return Invalid_operator;
        }
    }
   else if(ret == edit_mp3)
{
    if(argc >= 5)
    {
        if(Read_and_validation_for_edit(argv, argc, &Toedit) == success)
{
    // SET FLAG FIRST
    if(set_flag(&Toedit,argv) == failure)
    {
        printf("ERROR: Invalid edit option\n");
        return 0;
    }


    // THEN DO EDIT
    if(to_edit(&Toedit) == success)
    {
        printf("\n");
        printf("------------------SELECT EDIT DETAILS--------------------\n");
        printf("\n");
        printf("------------------SELECT EDIT OPTION---------------------\n");
        printf("\n");
        
        // Display specific message based on tag type
        if(strcmp(argv[2], "-t") == 0)
        {
            printf("---------------------CHANGE THE TITLE --------------------\n");
            printf("TITLE : %s\n", Toedit.new_value);
            printf("-----------------TITLE CHANGED SUCCESSFULLY---------------\n");
        }
        else if(strcmp(argv[2], "-a") == 0)
        {
            printf("---------------------CHANGE THE ARTIST --------------------\n");
            printf("ARTIST : %s\n", Toedit.new_value);
            printf("-----------------ARTIST CHANGED SUCCESSFULLY---------------\n");
        }
        else if(strcmp(argv[2], "-A") == 0)
        {
            printf("---------------------CHANGE THE ALBUM --------------------\n");
            printf("ALBUM : %s\n", Toedit.new_value);
            printf("-----------------ALBUM CHANGED SUCCESSFULLY---------------\n");
        }
        else if(strcmp(argv[2], "-y") == 0)
        {
            printf("---------------------CHANGE THE YEAR --------------------\n");
            printf("YEAR : %s\n", Toedit.new_value);
            printf("-----------------YEAR CHANGED SUCCESSFULLY---------------\n");
        }
        else if(strcmp(argv[2], "-g") == 0)
        {
            printf("---------------------CHANGE THE GENRE --------------------\n");
            printf("GENRE : %s\n", Toedit.new_value);
            printf("-----------------GENRE CHANGED SUCCESSFULLY---------------\n");
        }
        else if(strcmp(argv[2], "-c") == 0)
        {
            printf("---------------------CHANGE THE COMMENT --------------------\n");
            printf("COMMENT : %s\n", Toedit.new_value);
            printf("-----------------COMMENT CHANGED SUCCESSFULLY---------------\n");
        }
        
    }
}
    
        else
        {
            printf("ERROR: Failed to edit MP3 file\n");
        }
    }
    else
    {
        return Invalid_operator;
    }
    }
}
/* Check operation type */
OperationType check_operation_type(char *argv[])
{   
    //Checking if any argument is passed
    if (argv[1] == NULL)
        return Invalid_operator;

    //Checking if --help is passed
    if (strcmp(argv[1], "--help") == 0)
        return helpmenu;
    
    //Checking if -v is passed for view
    if (strcmp(argv[1], "-v") == 0)
        return view_mp3;
    
    //Checking if -e is passed for edit
    if (strcmp(argv[1], "-e") == 0)
        return edit_mp3;

    return Invalid_operator;
}

