#include <stdio.h>
#include <string.h>
#include "mp3_tag_reader.h"
void read_tags(char *filename)
{
    FILE *fp = fopen(filename, "r"); // open file in read mode
    if (fp == NULL)                  // check file is successfully open or not
    {
        printf("============================================================\n");
        printf("Error : Uable To Open File\n");
        printf("File Not Found\n");
        printf("============================================================\n");
        return;
    }
    char header[4];
    fread(header, 1, 4, fp);
    if (header[0] != 'I' && header[1] != 'D' && header[2] != '3' && header[3] != 3) // check version is correct or not
    {
        printf("============================================================\n");
        printf("Error : File Version Different\n");
        printf("This project only support to ID3 version 2.3\n");
        printf("============================================================\n");
        fclose(fp);
        return;
    }
    rewind(fp);              // Move the file pointer to the beginning
    fseek(fp, 10, SEEK_SET); // skip 10 bytes header

    char tag[5];
    unsigned char size[4];
    char data[1000];
    int data_size;
    printf("\n");
    printf("+--------------------------------------------------+\n");
    printf("|                  MP3 TAG READER                  |\n");
    printf("+--------------------------------------------------+\n");
    for (int i = 0; i < 6; i++) // compare 6 tags
    {
        fread(tag, 1, 4, fp); // read tag name
        tag[4] = '\0';

        fread(size, 1, 4, fp); // read size

        data_size = (size[0] << 24) | (size[1] << 16) | (size[2] << 8) | (size[3]);

        fseek(fp, 3, SEEK_CUR); // skip 3 bytes (2 bytes of flag and 1 byte of '\0')
        data_size = data_size - 1;
        fread(data, 1, data_size, fp); // read data
        data[data_size] = '\0';
        if (strcmp(tag, "TIT2") == 0) // check current tag is the title tag
        {
            printf("| %-13s: %-34s|\n", "Title", data);
        }
        else if (strcmp(tag, "TPE1") == 0) // check current tag is the artist tag
        {
            printf("| %-13s: %-34s|\n", "Artist", data);
        }
        else if (strcmp(tag, "TALB") == 0) // check current tag is the album tag
        {
            printf("| %-13s: %-34s|\n", "Album", data);
        }
        else if (strcmp(tag, "TYER") == 0) // check current tag is the year tag
        {
            printf("| %-13s: %-34s|\n", "Year", data);
        }
        else if (strcmp(tag, "TCON") == 0) // check current tag is the content tag
        {
            printf("| %-13s: %-34s|\n", "Content Type", data);
        }
        else if (strcmp(tag, "COMM") == 0) // check current tag is the comment tag
        {
            printf("| %-13s: %-34s|\n", "Comment", data);
            printf("+--------------------------------------------------+\n");
        }
    }
    fclose(fp); // Close the MP3 file
}
void edit_tag(char *filename, char *command, char *new_data)
{
    FILE *fp = fopen(filename, "r+"); // open mp3 file in read write mode
    if (fp == NULL)                   // check file is opened sucessfully or not
    {
        printf("============================================================\n");
        printf("Error : Unable To Open File\n");
        printf("File Not Found\n");
        printf("============================================================\n");
        return;
    }
    char header[4];
    fread(header, 1, 4, fp); // Read the first 4 bytes to check the ID3 header

    if (header[0] != 'I' && header[1] != 'D' && header[2] != '3' && header[3] != 3) // Check whether the file supports ID3 version 2.3
    {
        printf("============================================================\n");
        printf("Error : File Version Different\n");
        printf("This project only support to ID3 version 2.3\n");
        printf("============================================================\n");
        fclose(fp);
        return;
    }
    rewind(fp);              // Move the file pointer to the beginning
    fseek(fp, 10, SEEK_SET); // skip 10 byte header
    char tag[5];
    unsigned char size[4];
    int data_size;
    for (int i = 0; i < 6; i++) // compare 6 tags
    {
        fread(tag, 1, 4, fp); // Read the tag identifier
        tag[4] = '\0';

        fread(size, 1, 4, fp); // read the tag size
        data_size = (size[0] << 24) | (size[1] << 16) | (size[2] << 8) | size[3];

        fseek(fp, 3, SEEK_CUR); // skip 3 bytes (2 bytes of flag and 1 byte of '\0')
        data_size = data_size - 1;
        if (strcmp(tag, "TIT2") == 0) // Check whether the current tag is the title tag
        {
            if (strcmp(command, "-t") == 0) // Check whether the user selected the title edit command
            {
                if (strlen(new_data) <= data_size) // check new data size
                {
                    fwrite(new_data, 1, strlen(new_data), fp); // Write the new artist name
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("--------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New song title is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        if (strcmp(tag, "TPE1") == 0) // Check whether the current tag is the artist tag
        {
            if (strcmp(command, "-a") == 0) // Check whether the user selected the artist edit command
            {
                if (strlen(new_data) <= data_size) // check new data size
                {
                    fwrite(new_data, 1, strlen(new_data), fp);
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("--------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New artist name is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        if (strcmp(tag, "TALB") == 0) // Check whether the current tag is the album tag
        {
            if (strcmp(command, "-A") == 0) // Check whether the user selected the album edit command
            {
                if (strlen(new_data) <= data_size) // check new data size
                {
                    fwrite(new_data, 1, strlen(new_data), fp);
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("--------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New album name is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        if (strcmp(tag, "TYER") == 0) // Check whether the current tag is the year tag
        {
            if (strcmp(command, "-y") == 0) // Check whether the user selected the year edit command
            {
                if (strlen(new_data) <= data_size) // check new data size
                {
                    fwrite(new_data, 1, strlen(new_data), fp);
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("--------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New year is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        if (strcmp(tag, "TCON") == 0) // check whether the current tag is the content type tag or not
        {
            if (strcmp(command, "-c") == 0) // Check whether the user selected the content edit command
            {
                if (strlen(new_data) <= data_size) // check new data size
                {
                    fwrite(new_data, 1, strlen(new_data), fp);
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("--------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New content is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        if (strcmp(tag, "COMM") == 0) // check whether the current tag is the comment tag or not
        {
            if (strcmp(command, "-m") == 0) // Check whether the user selected the comment edit command
            {
                if (strlen(new_data) <= data_size)
                {
                    fwrite(new_data, 1, strlen(new_data), fp);
                    for (int j = strlen(new_data); j < data_size; j++)
                    {
                        fputc('\0', fp);
                    }
                    printf("---------------------------------------------------\n");
                    printf("Edited Successfully\n");
                    printf("---------------------------------------------------\n");
                    fclose(fp);
                    return;
                }
                else
                {
                    printf("New comment is too long\n");
                    fclose(fp);
                    return;
                }
            }
        }
        fseek(fp, data_size, SEEK_CUR);
    }
    printf("------------------------------------------------------------\n");
    printf("Tag not found / Invalid command\n");
    printf("------------------------------------------------------------\n");
    fclose(fp); // close MP3 file
}