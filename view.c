#include <stdio.h>
#include<string.h>
#include<stdlib.h>

#include "view.h"
#include "validate.h"

void view_tags(char *filename)
{
    //View/read code comes here

    //Open File
   FILE *fp = fopen(filename, "rb");

   if(fp == NULL)
   {
    printf("ERROR: File not found\n");
    return;
   }

   if(validate_id3v2_3(fp) == 0)
   {
    printf("ERROR: ID3v2.3.0 tag not found\n");
    fclose(fp);
    return;
   }

   printf("File opened successfully\n");

   //CHECK FILE SIZE
   fseek(fp, 0, SEEK_END);

   long file_size = ftell(fp);

   if(file_size <= 0)
   {
    printf("ERROR: File is empty\n");
    fclose(fp);
    return;
   }

   printf("File size: %ld bytes\n", file_size);

   //GO TO BEGINING
   fseek(fp, 0, SEEK_SET);

   //check ID3
   unsigned char header[10];

   if(fread(header, 1, 10, fp) != 10)
   {
      printf("ERROR: Unable to read ID3 header\n");
      fclose(fp);
      return;
   }

   printf("ID3 Tag fund\n");
   printf("ID3v2.3.0 detected\n");

   
   //READ FLAGS
   unsigned char flags;

   if(fread(&flags, 1, 1, fp) != 1)
   {
      printf("ERROR: Unable to read flags:\n");
      fclose(fp);
      return;
   }

   printf("Flags: %02X\n", flags);

   //READ TAG SIZE
   unsigned char tag_size[4];

   if(fread(tag_size, 1, 4, fp) != 4)
   {
      printf("ERROR: Unable to read tag size:\n");
      fclose(fp);
      return;
   }

    printf("Tag size bytes: %02X %02X %02X %02X\n",
     tag_size[0],
     tag_size[1],
     tag_size[2],
     tag_size[3]);

     //CONVERT TAG SIZE
     int total_size;

     total_size = ((tag_size[0] & 0x7F) << 21) |
             ((tag_size[1] & 0x7F) << 14) |
             ((tag_size[2] & 0x7F) << 7)  |
             ((tag_size[3] & 0x7F));

             printf("Tag size: %d bytes\n", total_size); 

   //READ FRAMES

      printf("\n Reading MP3 tags...\n");

      int bytes_read = 0;

      while (bytes_read < total_size)
      { 
       char frame_id[5];
       unsigned char frame_size[4];
       unsigned char frame_flags[2];

       //READ FRAME ID

       if(fread(frame_id, 1, 4, fp) != 4)
       { 
         printf("ERROR: Unable to read frame ID\n");
         break;
       }

       frame_id[4] = '\0';

        if(frame_id[0] == '\0')
        {
          break;
        }

        printf("\nFrame ID: %s\n", frame_id);

       //READ FRAME SIZE
       if(fread(frame_size, 1, 4, fp) != 4)
       {
         printf("ERROR: Unable to read frame size:\n");
         break;
       }


       printf("Frame size: %02X %02X %02X %02X\n", frame_size[0], frame_size[1], frame_size[2], frame_size[3]);
  
        //CONVERT FRAME SIZE
         int size;

        size = (frame_size[0] << 24) |
            (frame_size[1] << 16) |
            (frame_size[2] << 8)  |
            (frame_size[3]);
           printf("Frame size: %d bytes\n", size);

        if(size <= 0)
        {
          printf("Invalid frame size\n");
          break;
         }

        //READ FRAME FLAGS
        if(fread(frame_flags, 1, 2, fp) != 2)
        {
          printf("ERROR: Unable to read frame flags:\n");
          break;
        }

        printf("Frame flags: %02X %02X\n", frame_flags[0], frame_flags[1]);

        //ALLOCATE memory for frame data
        unsigned char *data = malloc(size);

        if(data == NULL)
        {
          printf("ERROR: Memory allocation failed\n:");
          break;
        }

        //READ FRAME DATA
        if(fread(data, 1, size, fp) != (size_t)size)
        {
         printf("ERROR: Unable to read frame data\n");
         free(data);
         break;
        }
     
        //ENCODING
        printf("\n");
        printf("Encoding: %02X\n", data[0]);

        //IDENTIFY FRAME
       
        if(strcmp(frame_id, "TIT2") == 0)
        {
          printf("Title: ");

           for(int i = 1; i < size; i++)
            printf("%c", data[i]);

          printf("\n");
        }

         else if(strcmp(frame_id, "TPE1") == 0)
          {
            printf("Artist: ");

            for(int i = 1; i < size; i++)
            printf("%c", data[i]);

            printf("\n");
        }
         else if(strcmp(frame_id, "TALB") == 0)
        {
            printf("Album: ");

            for(int i = 1; i < size; i++)
            printf("%c", data[i]);

           printf("\n");
        }
        else if(strcmp(frame_id, "TYER") == 0)
        {
           printf("Year: ");

           for(int i = 1; i < size; i++)
             printf("%c", data[i]);

            printf("\n");
        }
        else if(strcmp(frame_id, "TCON") == 0)
        {
            printf("Genre: ");

            for(int i = 1; i < size; i++)
            printf("%c", data[i]);

            printf("\n");
        }
        else if(strcmp(frame_id, "COMM") == 0)
        {
            printf("Comment: ");

            for(int i = 1; i < size; i++)
              printf("%c", data[i]);

            printf("\n");
        }
        else if(strcmp(frame_id, "APIC") == 0)
        {
         printf("Attached Picture: JPEG image\n");
        } 
        
        else
        {
          printf("Unknown frame\n");
        }

         //FREE MEMORY
        free(data);

        //10 bytes frame header + frame data
        bytes_read = bytes_read + 10 + size;

      }

      fclose(fp);
}