#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include "edit.h"
#include "validate.h"

void edit_tags(char *filename)
{
    //edit code comes here
    int choice;

    printf("\n");
     printf("================================\n");
    printf("          MP3 TAG EDITOR\n");
    printf("================================\n");
    
    printf("1. Edit Title\n");
    printf("2. Edit Artist\n");
    printf("3. Edit Album\n");
    printf("4, Edit Year\n");
    printf("5. Edit Genre\n");
    printf("6. Edit Comment\n");
    printf("7. Exit\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if(choice == 7)
    {
        printf("Exiting exit mode...\n");
        return;
    }

    if(choice < 1 || choice > 6)
    {
        printf("Invalid choice\n");
        return;
    }

    //SELECT FRAME ID

    char target_frame[5];

    switch(choice)
    {
        case 1:
          strcpy(target_frame, "TIT2");
          break;

        case 2:
          strcpy(target_frame, "TPE1");
          break;

        case 3:
          strcpy(target_frame, "TALB");
          break;

        case 4:
          strcpy(target_frame, "TYER");
          break;

        case 5:
          strcpy(target_frame, "TCON");
          break;

        case 6:
          strcpy(target_frame, "COMM");
          break;
    }

    //GET NEW VALUE

    char new_value[500];

    getchar();

    printf("Enter new value: ");

    fgets(new_value, sizeof(new_value), stdin);

    new_value[strcspn(new_value, "\n")] = '\0';

    printf("\nSelected frame : %s\n", target_frame);
    printf("New value  :%s\n", new_value);

    //OPEN ORIGINAL MP3

    FILE *fp = fopen(filename, "rb");

    if(fp == NULL)
    {
        printf("ERROR: Unable to open MP3 FILE\n");
        return;
    }

    //VALIDATE ID3v2.3.0
    if(validate_id3v2_3(fp) == 0)
    {
        printf("ERROR: ID3v2.3.0 tag not found\n");
        fclose(fp);
        return;
    }

    //go to BEGINNING
    fseek(fp, 0 ,SEEK_SET);

    //CREATE TEMPORARY FILE

    FILE *temp = fopen("temp.mp3", "wb");

    if(temp == NULL)
    {
        printf("ERROR: Unable to create temporary file\n");
        fclose(fp);
        return;
    }

    //READ ID3 HEADER

    unsigned char header[10];

    if(fread(header, 1, 10, fp) != 10)
    {
        printf("ERROR: Unable to read ID3 header\n");
        fclose(fp);
        fclose(temp);

        return;
    }

    //WRITE ID3 HEADER TO TEMP FILE

    fwrite(header, 1, 10, temp);

    //GET TAG SIZE

    int total_size;

    total_size = ((header[6] & 0x7F) << 21) |
                 ((header[7] & 0x7F) << 14) |
                 ((header[8] & 0x7F) << 7)  |
                 (header[9] & 0x7F);

    int bytes_read = 0;
    int edited = 0;
    int new_tag_size = total_size;

    //READ FRAMES

    while(bytes_read < total_size)
    {
        char frame_id[5];

        unsigned char frame_size_bytes[4];

        unsigned char frame_flags[2];

        //READ FRAME ID

        if(fread(frame_id, 1, 4, fp) != 4)
           break;

        frame_id[4] = '\0';
        //CHECK PADDING

        if(frame_id[0] == '\0')
        {
           int padding_size = total_size - bytes_read;

           for(int i = 0; i < padding_size; i++)
           {
            unsigned char zero = 0;

            fwrite(&zero, 1, 1, temp);
           }
           bytes_read = total_size;

            break;
        }

        //READ FRAME SIZE
        if(fread(frame_size_bytes, 1, 4, fp) != 4)
          break;

        //CONVERT FRAME SIZE

        int old_size;

        old_size = (frame_size_bytes[0] << 24) |
                   (frame_size_bytes[1] << 16) |
                   (frame_size_bytes[2] << 8)  |
                   frame_size_bytes[3];

        //READ FRAME FLAGS

        if(fread(frame_flags, 1, 2, fp) != 2)
           break;

        //ALLOCATE MEMORY

        unsigned char *old_data = malloc(old_size);

        if(old_data == NULL)
        {
            printf("ERROR: Memory allocation failed\n");
            break;
        }

        //READ OLD FRAME DATA

        if(fread(old_data, 1, old_size, fp) != (size_t)old_size)
        {
            free(old_data);
            break;
        }

        //check SELECTED FRAME
        if(strcmp(frame_id, target_frame) == 0 && edited == 0)
        {
           /*
             * New frame:
             *
             * Byte 0 = encoding
             * Remaining bytes = new text
             */
             
            int new_size = strlen(new_value) + 1;

            new_tag_size = new_tag_size - old_size + new_size;
            
            unsigned char *new_data = malloc(new_size);

            if(new_data == NULL)
            {
                printf("ERROR: Memory allocation failed\n");

                free(old_data);
                break;
            }

            // Encoding = 0

            new_data[0] = 0;

            //copy new text

            strcpy((char *)&new_data[1], new_value);

            //write FRAME ID

            fwrite(frame_id, 1, 4, temp);

            //convert new size to 4 bytes

            unsigned char new_size_bytes[4];

            new_size_bytes[0] = (new_size >> 24) & 0xFF;
            new_size_bytes[1] = (new_size >> 16) & 0xFF;
            new_size_bytes[2] = (new_size >> 8) & 0xFF;
            new_size_bytes[3] = new_size & 0xFF;

            //write NEW SIZE

            fwrite(new_size_bytes, 1, 4, temp);

            //Write original flags

            fwrite(frame_flags, 1, 2, temp);

            //Write new data

            fwrite(new_data, 1, new_size, temp);

            printf("\n%s updated successfully!\n", target_frame);

            free(new_data);

            edited = 1;
        }
        else
        {
            //COPY ORIGINAL FRAME
            fwrite(frame_id, 1, 4, temp);

            fwrite(frame_size_bytes, 1, 4, temp);

            fwrite(frame_flags, 1, 2, temp);

            fwrite(old_data, 1, old_size, temp);
        }

        free(old_data);

        //move to next frame
        bytes_read = bytes_read + 10 + old_size;
    }

    //copy remaining MP3 audio data

    unsigned char buffer[4096];

    size_t count;

    while((count = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        fwrite(buffer, 1, count, temp);
    }

    fclose(fp);

    header[6] = (new_tag_size >> 21) & 0x7F;
    header[7] = (new_tag_size >> 14) & 0x7F;
    header[8] = (new_tag_size >> 7) & 0x7F;
    header[9] = new_tag_size & 0x7F;

    fseek(temp, 0, SEEK_SET);

    fwrite(header, 1, 10, temp);

    fclose(temp);

    //Tag was notf found

    if(edited == 0)
    {
        printf("\nERROR: Selected tag was not found\n");
        remove("temp.mp3");
        return;
    }

    //REPLACE ORIGINAL FILE

    if(remove(filename) != 0)
    {
        printf("ERROR: Unable to remove original file:\n");
        remove("temp.mp3");
        return;
    }

    if(rename("temp.mp3", filename) != 0)
    {
        printf("ERROR: Unable to rename temporary file\n");
        return;
    }

    printf("MP3 file updated successfully!\n");
}