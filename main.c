#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include "view.h"
#include "edit.h"
#include "validate.h"

int main(int argc, char *argv[])
{
   if(argc < 2)
   {
      printf("ERROR: No option provided\n");
      printf("Use -h for help\n");
      return 1;
   }

   //HELP
   if(strcmp(argv[1], "-h") == 0)
   {
      printf("\nMP3 TAG READER\n");
      printf("-------------------------\n");
      printf("-r <file.mp3> : Read MP3 tags\n");
      printf("-v <file.mp3> : View MP3 information\n");
      printf("-h            : Help\n");

      return 0;
   }

   //Read / edit requires a filename
   
   if(argc < 3)
   {
      printf("ERROR: MP3 file name not provided\n");
      printf("Use: ./mp3 tag -r sample.mp3\n");
      return 1;
   }

   char *filename = argv[2];
   //validate file extension

   if(validate_extension(filename) == 0)
   {
      printf("ERROR: Invalid file extension\n");
      printf("Please provide an MP3 file\n");
      return 1;
   }

   if(validate_file(filename) == 0)
   {
      printf("ERROR: Unable to open file or file is empty:\n");
      return 1;
   }

   //VIEW
   if(strcmp(argv[1], "-v") == 0)
   {
      view_tags(filename);
   }

   //EDIT
   else if(strcmp(argv[1], "-e") == 0)
   {
      edit_tags(filename);
   }

   //INVALID OPTION
   else
   {
      printf("ERROR: Invalid option\n");
      printf("Use -h for help\n");
      return 1;
   }

   return 0;

}
