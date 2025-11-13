#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *dot;
    if(argv[2] == NULL)
    {
        printf(".bmp is not present\n");
        return e_failure;
    }
    if(strstr(argv[2],".bmp") != NULL)
    {
        printf(".bmp is present\n");
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf(".bmp is not present\n");
        return e_failure;
    }
    
    if(argv[3] == NULL)
    {
        strcpy(decInfo->dsecret_fname, "de_secret");
        printf("No output filename provided.\nDefault file name -> %s\n",decInfo->dsecret_fname);
    }
    else if(strrchr(argv[3],'.') != NULL )
    {
        dot = strrchr(argv[3],'.');
        if (dot != NULL)
            *dot = '\0';
        strcpy(decInfo->dsecret_fname, "de_secret");
        printf("Output file name provided (without extension): %s\n",decInfo->dsecret_fname);
    }
    else
    {
       strcpy(decInfo->dsecret_fname, "de_secret");
       printf("Output file name provided: %s\n",decInfo->dsecret_fname);
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(dec_open_files(decInfo) == e_success)
    {
        printf("Opening of files successfull\n");
    }
    else
    {
        printf("Opening of files un-successfull\n");
        return e_failure;
    }
    if(skiping_bmp_header(decInfo) == e_success)
    {
        printf("Skiping of bmp header is successfull\n");
    }
    else
    {
        printf("Skiping of bmp header is un-successfull\n");
        return e_failure;
    }
    if(decode_magic_string_size(decInfo) == e_success)
    {
        printf("Magic string size decoded successfull\n");
    }
    else
    {
        printf("Magic string size decoded un-successfull\n");
        return e_failure;
    }
    if(decode_magic_string(decInfo) == e_success)
    {
        printf("Magic string decode successfull\n");
    }
    else
    {
        printf("Magic string decode un-successfull\n");
        return e_failure;
    }
    if(decode_secret_file_extn_size(decInfo) == e_success)
    {
        printf("Decode of secret file extn size is successfull\n");
    }
    else
    {
        printf("Decode of secret file extn size is un-successfull\n");
        return e_failure;
    }
    if(decode_secret_file_extn(decInfo) == e_success)
    {
        printf("Decode of secret file extn is successfull\n");
        printf("Final output file name: %s\n", decInfo->dsecret_fname);
    }
    else
    {
        printf("Decode of secret file extn is un-successfull\n");
    }
    if(decode_secret_file_size(decInfo) == e_success)
    {
        printf("Decode secret file size successfull\n");
    }
    else
    {
        printf("Decode secret file size un-successfull\n");
        return e_failure;
    }
    if(decode_secret_file_data(decInfo) == e_success)
    {
        printf("Decode secret file data is successfull\n");
    }
    else
    {
        printf("Decode secret file data is un-successfull\n");
    }

    return e_success;
}

Status dec_open_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image==NULL)
    {
        printf("%s file is not present\n",decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status skiping_bmp_header(DecodeInfo *decInfo)
{
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    return e_success;
}

Status decode_magic_string_size(DecodeInfo *decInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_lsb_to_size(&decInfo->magic_string_size,buffer);
    return e_success;
}


Status decode_lsb_to_size(int *size, char *imageBuffer)
{
    *size = 0;
    for (int i = 0; i < 32; i++)
    {
        *size |= (imageBuffer[i] & 1) << i;
    }
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[8];

    printf("Decoded magic string: ");
    for (int i = 0; i < decInfo->magic_string_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_lsb_to_byte(&decInfo->magic_string[i], buffer);
    }

    decInfo->magic_string[decInfo->magic_string_size] = '\0';

    printf("%s\n", decInfo->magic_string);

    return e_success;
}


Status decode_lsb_to_byte(char *data, char *image_buffer)
{
    *data = 0;
    for (int i = 0; i < 8; i++)
    {
        *data |= (image_buffer[i] & 1) << i;
    }
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);

    decode_lsb_to_size(&decInfo->extn_size, buffer);
    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];

    printf("Decoded secret file extn: ");
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_lsb_to_byte(&decInfo->extn[i], buffer);
    }
    decInfo->extn[decInfo->extn_size] = '\0';

    printf("%s\n", decInfo->extn);

    strcat(decInfo->dsecret_fname, decInfo->extn);

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];

    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    decode_lsb_to_size(&decInfo->size_dsecret_file,buffer);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];

    for (int i = 0; i < decInfo->size_dsecret_file; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_lsb_to_byte(&decInfo->dsecret_data[i], buffer);
    }
    decInfo->dsecret_data[decInfo->size_dsecret_file] = '\0';

    strcat(decInfo->dsecret_fname, decInfo->extn);

    decInfo->fptr_dsecret = fopen(decInfo->dsecret_fname, "w");

    if (decInfo->fptr_dsecret == NULL)
    {
        printf("Error: Unable to open %s for writing.\n", decInfo->dsecret_fname);
        return e_failure;
    }

    fwrite(decInfo->dsecret_data, 1, decInfo->size_dsecret_file, decInfo->fptr_dsecret);

    printf("Decoded secret data successfully written to %s\n", decInfo->dsecret_fname);

    fclose(decInfo->fptr_dsecret);

    return e_success;
}