#include<stdio.h>
#include<string.h>

#include "validate.h"

int validate_extension(char *filename)
{
    char *extension;

    extension = strrchr(filename, '.');

    if(extension == NULL)
    {
        return 0;
    }

    if(strcmp(extension, ".mp3") == 0)
    {
        return 1;
    }
    return 0;
}

int validate_file(char *filename)
{
    FILE *fp;

    fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        return 0;
    }

    fseek(fp, 0, SEEK_END);

    long size = ftell(fp);

    fclose(fp);

    if(size <= 0)
    {
        return 0;
    }
    return 1;
}

int validate_id3v2_3(FILE *fp)
{
    unsigned char header[5];

    fseek(fp, 0 ,SEEK_SET);

    if(fread(header, 1, 5, fp) != 5)
    {
        return 0;
    }

    //check ID3

    if(header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        return 0;
    }

    if(header[3] != 3 || header[4] != 0)
    {
        return 0;
    }
    
    return 1;
}

