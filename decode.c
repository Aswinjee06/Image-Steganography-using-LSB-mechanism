#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
//This is for opening the file
Status open_file(DecodeInfo *decInfo)
{
    // Src Image file
    decInfo -> fptr_src_image = fopen(decInfo->src_image_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo -> src_image_fname);

    	return e_failure;
    }
    fseek(decInfo -> fptr_src_image, 54, SEEK_SET);
    return e_success;
}
//This is read and validation checking for decoding
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo,int argc) 
{
    if(strstr(argv[2], ".bmp"))
    {
        strcpy(decInfo -> src_image_fname, argv[2]);
    }
    else
    {
        printf("Error : .bmp file not found\n");
        return e_failure;
    }
    if(argv[3] != NULL)
    {
        strcpy(decInfo -> secret_fname, argv[3]);
    }
    else
    {
        strcpy(decInfo -> secret_fname, "decode");
    }
    return e_success;
}
//This is for decoding magic string
Status decode_magic_string(char *magic_string,DecodeInfo *decInfo)
{
    char buffer[8];
    char string[3];
    for(int i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, sizeof(char), 8, decInfo -> fptr_src_image);
        string[i] = decode_byte_to_lsb(buffer);
        if(string[i] != magic_string[i])
        {
            printf("magic string mismatched\n");
            return e_failure;
        }
    }
    string[strlen(magic_string)] = '\0';
    return e_success;
}
//This is for decoding secret extension size
Status decode_secret_extn_size(DecodeInfo *decInfo)   
{
    char buffer[32];
    fread(buffer, sizeof(char), 32, decInfo -> fptr_src_image);
    decInfo -> size_extn = decode_size_to_lsb(buffer);
    return e_success;
}
//This is for decoding secret file extension
Status decode_secret_file_extn( DecodeInfo *decInfo)  
{
    char string[decInfo->size_extn + 1];
    int i = 0;
    char buffer[8];
    for(i = 0; i < decInfo -> size_extn; i++)
    {
        fread(buffer, sizeof(char),8,decInfo->fptr_src_image);
        string[i] = decode_byte_to_lsb(buffer);
    }
    string[i] = '\0';
    if (!strstr(decInfo->secret_fname, "."))  // No extension already
    {
        strcat(decInfo->secret_fname, string);
    }
    return e_success;
}
//This is for decoding secret file size
Status decode_secret_file_size( DecodeInfo *decInfo)  
{
    char buffer[32];
    fread(buffer, sizeof(char), 32, decInfo -> fptr_src_image);
    decInfo->size_secret_file = decode_size_to_lsb(buffer);
    return e_success;  
}
//This is for decoding secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)  
{
    char string[decInfo -> size_secret_file + 1];
    char buffer[8];
   
    decInfo->fptr_secret=fopen(decInfo->secret_fname, "w");
    if (decInfo -> fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "Unable to open file %s\n", decInfo -> secret_fname);

    	return e_failure;
    }
    int i = 0;
    for( i = 0; i < decInfo -> size_secret_file; i++)
    {
        fread(buffer, sizeof(char), 8, decInfo -> fptr_src_image);
        string[i] = decode_byte_to_lsb(buffer);
    }
    string[i] = '\0';
    fwrite(string, sizeof(char), decInfo->size_secret_file, decInfo->fptr_secret);
    return e_success;
}
//Decode byte to lsb
char decode_byte_to_lsb(char *image_buffer)
{
    char ch = 0;
    for(int i = 0; i < 8; i++)
    {
        int get = image_buffer[i] & 1;
        ch = ch | (get << (7 - i));
    }
    return ch;
}
//Decode size to lsb
int decode_size_to_lsb(char *image_buffer)
{
    int ch = 0;
    for(int i = 0; i < 32; i++)
    {
        int get=image_buffer[i] & 1;
        ch = ch | (get << (31 - i));
    }
    return ch;
}
//This is for do decoding 
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_file(decInfo) == e_failure)
    {
        printf("Error, File is not opened\n");
        return e_failure;
    }
    else
    {
        printf("Successfully File opened\n");
    }
    if(decode_magic_string(MAGIC_STRING,decInfo) == e_failure)
    {
        printf("Error, Magic string is not decoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Magic string decoded\n");
    }
    if(decode_secret_extn_size(decInfo) == e_failure)
    {
        printf("Error, secret file extension size is not decoded \n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file extension  size decoded\n");
    }
    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("Error, secret file extension is not decoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file extension decoded\n");
    }
    if(decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Error, secret file size is not decoded\n ");
        return e_failure;
    }
    else
    {
        printf("Successfully secret file size decoded\n");
    }
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("Error, secret file data is not decoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file data decoded\n");
        return e_success;
    }
}