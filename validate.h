#ifndef VALIDATE_H
#define VALIDATE_H

#include<stdio.h>

int validate_extension(char *filename);
int validate_file(char *filename);
int validate_id3v2_3(FILE *fp);

#endif