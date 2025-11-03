#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
/* Get File pointers for i/p and o/p files */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
    	return e_failure;
    }
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
    	return e_failure;
    }
    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    return e_success;
}
/* Read and validate Encode args from argv */
Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo,int argc)//step1,2,3 is for source image validation if is there then we have to store in pointer that image address
{
    /*if(argc <4)
    {
        printf("Invalid argument, please give atleast 4 arguments.\n");
    }
    char *str=argv[2];
    if(str==NULL)
    {
        printf("These file don't contain 4 files\n");
        return -1;
    }*/

    //step1:check if argv[2] is .bmp file or not , if yes goto step2, if not goto step3
    //step2:store the src_image in encInfo -> src_image_fname
    //step3:print the erroe message and return e_failure
    if(strstr(argv[2], ".bmp") == NULL)
    return e_failure;
    strcpy(encInfo -> src_image_fname, argv[2]);
    //step4:check if the argv[3] is .txt file,if yes goto step5,if not goto step6//4,5,6 secret validation
    //step5:store the secret_file name in secret_fname and store the extension in extn_sec_file
    //step6:print the error message and return e_failure
    if(strstr(argv[3], ".txt") == NULL)
    return e_failure;
    strcpy(encInfo -> secret_fname, argv[3]);
    //step7:check if argv[4] is passed or not , if yes goto step8,if no goto step11
    //step8:check the file is .bmp or not , if yes goto step9,if not goto step10
    //step9:store the file name in stego_image_fname
    if(argc == 4)
    {
        strcpy(encInfo -> stego_image_fname, "dup.bmp");
        return e_success;
    }
    if(strstr(argv[4], ".bmp") == NULL)
    return e_failure;
    strcpy(encInfo -> stego_image_fname, argv[4]);
    return e_success;
    //step10:print the erroe message and return e_failure
    //step11:print the msg and store the default file name[stego.bmp] in stego_image_fname
    //return e_success
}
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    //step1 : move the position to the end of file
    uint get_file_size = ftell(fptr);
    //step2 : return the pos [ftell]
    return get_file_size;
}
Status check_capacity(EncodeInfo *encInfo)
{
   uint image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image); //source image file size
   encInfo -> size_secret_file =  get_file_size(encInfo -> fptr_secret);   //secret image file size
   if((image_capacity > 54 + strlen(MAGIC_STRING) * 8) + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8))
   {
    return e_success;
   }
   else
   { 
      return e_failure;
   }
}
Status encode_size_to_lsb(char data, char *image_buffer)
{
    //step1:get the msb bit in data
    //step2:clear the lsb bit in image buffer
    //step3:step1 | step2
    for(int i = 0; i < 32; i++)
    {
      image_buffer[i]=(unsigned)(data & (1 << 31 - i)) >> 31 - i | image_buffer[i] & ~ 1;
    } 
    return e_success;
}
/*Encode a byte into LSB of image data array*/
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //step1:get the msb bit in data
    //step2:clear the lsb bit in image buffer
    //step3:step1 | step2
    for(int i = 0; i < 8; i++)
    {
      image_buffer[i] = (unsigned)(data & (1 << 7 - i)) >> 7 - i | image_buffer[i] & ~ 1;
    }
    return e_success;
}
/* Store Magic String */
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
  encode_data_to_image(magic_string, strlen(magic_string), encInfo -> fptr_src_image, encInfo -> fptr_stego_image);
  return e_success;
}
/* Encode data to image */
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i = 0; i < size; i++)
    {
      fread(image_buffer, 8, 1, fptr_src_image); //step1 : read the 8 bytes from the source_image
      encode_byte_to_lsb(data[i], image_buffer); //step2 : call the encode_byte_to_lsb(data[i],image_buffer);
      fwrite(image_buffer, 8, 1, fptr_stego_image); //step3 : write the 8 bytes to the stego_image
    }
    return e_success;
}
/* Copy bmp image header */
Status copy_bmp_header(FILE *src,FILE *dest)
{
    rewind(src);//already we did move the file pointer with width and height 18 to 22 22 to 26 so again we have to take back so we did use rewind
    char buffer[54];
    fread(buffer, 54, 1, src);//read 54 bytes from src and store into buffer 
    fwrite(buffer, 54, 1, dest);//write 54 bytes to dest 
    //we have to check is it copy or not how means (hd dest_msg)
    return e_success;
}
/* Encode secret extension size */
Status encode_secret_extn_size(long extn_size,EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);  //read 32 bytes from src
    encode_size_to_lsb(extn_size, image_buffer);  //call the size_to_lsb();
    fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);  //write 32 bytes to the dest
    return e_success;
}
/* Encode secret file size */
Status encode_secret_file_size(long file_size,EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);  //read 32 bytes from src
    encode_size_to_lsb(file_size, image_buffer);  //call the size_to_lsb();
    fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);  //write 32 bytes to the dest
    return e_success;
}
/* Encode secret file size extension*/
Status encode_secret_file_extn(char *extn_size,EncodeInfo *encInfo)
{
    encode_data_to_image(encInfo -> extn_secret_file, strlen(encInfo -> extn_secret_file), encInfo -> fptr_src_image, encInfo -> fptr_stego_image);  //(ext,strlen(extn)); //call a data_to_image(ext,strlen(extn)
    return e_success;
}
/* Encode secret file data*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char data[encInfo -> size_secret_file];
    rewind(encInfo -> fptr_secret);
    fread(data, encInfo -> size_secret_file, 1, encInfo -> fptr_secret);
    //read the secret data and stored into the data[array name]
    encode_data_to_image(data, encInfo -> size_secret_file, encInfo -> fptr_src_image, encInfo -> fptr_stego_image);  //pass 2 file pointers///file ptr means here src and destination pointer
}
/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
   char ch;
   while(fread(&ch, 1, 1, fptr_src) > 0)
   {
    fwrite(&ch, 1, 1, fptr_dest);
   }
}
/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_failure)
    {
        //print the error message
        printf("Error, File not opened\n");
        return e_failure;
    }
    else
    {
       printf("Successfully file opened\n");//print the success message
    }
    if(check_capacity(encInfo) == e_failure)
    {
        //print the error message
        printf("Error in check capacity\n"); 
        return e_failure;
    }
    else
    {
       printf("Successfully checked capacity\n");//print the success message
    }
    if(copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_failure) 
    {
        //print the error message
        printf("Error, bmp header is not encoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully bmp header is encoded\n");//print the success message
    }
    if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure)
    {
        //print the error message
        printf("Error, Magic string is not encoded\n"); 
        return e_failure;
    }
    else
    {
        printf("Successfully Magic string is encoded\n");//print the success message
    }
    if(encode_secret_extn_size(strlen(encInfo -> extn_secret_file),encInfo) == e_failure)
    {
        //print the error message
        printf("Error, secret file extension size is not encoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully secret file extension size is encoded\n");//print the success message
    }
    if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_failure)
    {
        //print the error message
        printf("Error, Secret file extension is not encoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file extension is encoded\n");//print the success message
    }
    if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) == e_failure)
    {
        //print the error message
        printf("Error, Secret file size is not encoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file size is encoded\n");//print the success msg
    }
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        //print the error message
        printf("Error, Secret file data is not encoded\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Secret file data is encoded\n"); //print the success msg
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
    {
        //print the error message
        printf("Error, Remaining data is not done\n");
        return e_failure;
    }
    else
    {
        printf("Successfully Remaining data is encoded\n");//print the success msg
        return e_success;
    }
}