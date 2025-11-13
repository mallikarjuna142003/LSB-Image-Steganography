#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    if(check_operation_type(argv) == e_encode)
    {
        printf("You choosed encoding\n");

        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv,&encInfo) == e_success)
        {
            printf("so, Read and validate is successfull\n");
            if(do_encoding(&encInfo) == e_success)
            {
                printf("encoding is successfull\n");
            }
            else
            {
                printf("encoding is un-successfull\n");
            }
        }
        else
        {
            printf("Read and validate is un-successfull\n");
            return e_failure;
        }
    }
    else if(check_operation_type(argv) == e_decode)
    {
        printf("You choosed decoding\n");

        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo) == e_success)
        {
            printf("Read and validation is successfull\n");
            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding is successfull\n");
            }
            else
            {
                printf("Decoding is un-successfull\n");
            }
        }
        else
        {
            printf("Read and validation is un-successfull\n");
            return e_failure;
        }
    }
    else
    {
        printf("Pass correct arguments\n");
        printf("./a.out -e beautiful.bmp secret.txt --> for encoding\n");
        printf("./a.out -d stego.bmp --> for decoding\n");
    }
    return e_success;
    
}

OperationType check_operation_type(char *argv[])
{
    if(argv[1] == NULL)
        return e_unsupported;
    if(strcmp(argv[1],"-e") == 0)
        return e_encode;
    else if(strcmp(argv[1],"-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}