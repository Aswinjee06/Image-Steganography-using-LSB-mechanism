#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"
OperationType check_operation_type(char *argv, int argc)
{
    //step1:check if argv is -e or not,if not go to step 3
    if(strcmp(argv,"-e") == 0)
    {
        return e_encode;
    }
    //step2:if it is -e
    //return e_encode
    if(strcmp(argv,"-d") == 0)
    {
       return e_decode;
    }
    return e_unsupported;
    //step3:check if argv is -d or not,if yes go to step4,if not go to step5
    //step4:return e_decode   
    //step5:return e_unsupported
}
int main(int argc,char* argv[])
{
if (argc < 2)
    {
        fprintf(stderr, "ERROR: Insufficient arguments\n");
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  Encoding: %s -e <image.bmp> <secret.txt> [stego.bmp]\n", argv[0]);
        fprintf(stderr, "  Decoding: %s -d <stego.bmp> [output.txt]\n", argv[0]);
        return 1;
    }
   int ret = check_operation_type(argv[1], argc);//function call
   if(ret == e_encode)//e_encode nothing but enum 0
   { 
        if (argc < 4)
        {
            fprintf(stderr, "ERROR: Not enough arguments for encoding\n");
            fprintf(stderr, "Usage: %s -e <image.bmp> <secret.txt> [stego.bmp]\n", argv[0]);
            return 1;
        }
        printf("Do encoding\n");
        EncodeInfo decInfo;
        if(read_and_validate_encode_args(argv,&decInfo,argc) == e_success)//return value is status i.e success or failure
        {
            printf("Successfully read and validation executed\n");
            if(do_encoding(&decInfo) == e_success)
            {
                printf("Encode done successfully");
            }
            else
            {
                printf("Error in Encoding\n");
                return e_failure;
            }
        }
        else
        {
            printf("Error in read and validation in encoding\n");//print the erroe message and stop here
            return e_failure;
        }  
   }
   else if(ret == e_decode)
   {
        if (argc < 3)
        {
            fprintf(stderr, "ERROR: Not enough arguments for decoding\n");
            fprintf(stderr, "Usage: %s -d <stego.bmp> [output.txt]\n", argv[0]);
            return 1;
        }
        printf("Do decoding\n");
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo,argc) == e_success)//return value is status i.e success or failure
        {
            printf("Successfully read and validation executed\n");
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decode done successfully");
            }
            else
            {
                printf("Error in decoding\n");
                return e_failure;
            }  
        }
   }
   else
   {
        printf("Please provide correct arguement\n"); //print the error message and stop here
        return 0;
   }
}