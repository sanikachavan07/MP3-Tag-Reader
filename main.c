#include<stdio.h>
#include<string.h>
#include"mp3_tag_reader.h"
int main(int argc, char *argv[])
{
    if(argc == 2)
    {
        if(strcmp(argv[1],"--help")==0)
        {
            printf("----------------------------------------------------------------------\n");
            printf("HELP MENU : \n");
            printf("1. -v -> to view mp3 file contents\n");
            printf("2. -e -> to edit mp3 file contents\n");
            printf("         2.1. -t -> to edit song title\n");
            printf("         2.2. -a -> to edit artist name\n");
            printf("         2.3. -A -> to edit album name\n");
            printf("         2.4. -y -> to edit year\n");
            printf("         2.5. -c -> to edit content\n");
            printf("         2.6. -m -> to edit comment\n");
            printf("----------------------------------------------------------------------\n");
        }
        else
        {
            printf("\n-----------------------------------------------------------------------------------------\n");
            printf("Error: ./a.out : INVALID ARGUMENTS\n");
            printf("USAGE :\n");
            printf("To view please pass like: ./a.out -v mp3filename\n");
            printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
            printf("To get help pass like: ./a.out --help\n");
            printf("-----------------------------------------------------------------------------------------\n");
        }
        return 1;
    }
    else if(argc == 3)
    {
        if(strcmp(argv[1],"-v")==0)
        {
            read_tags(argv[2]);
        }
        else
        {
            printf("\n-----------------------------------------------------------------------------------------\n");
            printf("Error: ./a.out : INVALID ARGUMENTS\n");
            printf("USAGE :\n");
            printf("To view please pass like: ./a.out -v mp3filename\n");
            printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
            printf("To get help pass like: ./a.out --help\n");
            printf("-----------------------------------------------------------------------------------------\n");
        }
        return 1;
    }
    else if(argc == 5)
    {
        if(strcmp(argv[1],"-e")==0)
        {
            edit_tag(argv[4],argv[2],argv[3]);
        }
        else
        {
            printf("\n-----------------------------------------------------------------------------------------\n");
            printf("Error: ./a.out : INVALID ARGUMENTS\n");
            printf("USAGE :\n");
            printf("To view please pass like: ./a.out -v mp3filename\n");
            printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
            printf("To get help pass like: ./a.out --help\n");
            printf("-----------------------------------------------------------------------------------------\n");
        }
        return 1;
    }
    else
    {
        printf("\n-----------------------------------------------------------------------------------------\n");
        printf("Error: ./a.out : INVALID ARGUMENTS\n");
        printf("USAGE :\n");
        printf("To view please pass like: ./a.out -v mp3filename\n");
        printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
        printf("To get help pass like: ./a.out --help\n");
        printf("-----------------------------------------------------------------------------------------\n");
        return 1;
    }
}