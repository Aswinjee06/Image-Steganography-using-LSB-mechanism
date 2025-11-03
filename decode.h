#ifndef DECODE_H
#define DECODE_H

#include "types.h" 

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Source Image info */
    char src_image_fname[30];//to store the sourse image
    FILE *fptr_src_image;//to store the address of bmp file

    /* Secret File Info */
    char secret_fname[20];//to store(secter file name)
    FILE *fptr_secret;//to store the address of secret file
    char extn_secret_file[MAX_FILE_SUFFIX];//extension of secret file
    long size_secret_file;
    long size_extn;

} DecodeInfo;


/* Check operation type */
OperationType check_operation_type(char *argv,int argc);//

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo,int argc);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_file(DecodeInfo *decInfo);

/* Store Magic String */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

Status decode_secret_file_size(DecodeInfo *decInfo);


Status decode_secret_extn_size(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);


char decode_byte_to_lsb(char *image_buffer);


int decode_size_to_lsb(char *image_buffer);
#endif