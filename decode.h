#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types


#define MAX_BUF_SIZE 8

typedef struct _DecodeInfo
{
    /*Stego file info*/
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_buffer[MAX_BUF_SIZE];

    /*Output file info*/
    char *output_file_fname;
    FILE *fptr_output_file;
    char *output_file_extn;
    int output_file_extn_size;
    int output_file_size;
    char output_data[MAX_BUF_SIZE];

}DecodeInfo;


/*Decode operation functions*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *encInfo);

/*Do the decoding of the secret msg.. this main function will be called in the main() */
Status do_decoding(DecodeInfo *decInfo);

/*It will decode the magic string and check with the user enterred password */
Status decode_MAGIC_STRING(const char *password,int size, DecodeInfo *decInfo);

/*It will read the file extn type and open a output file accordingly*/
Status decode_open_files(DecodeInfo *decInfo);

/*It will decode the file extn size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);  // DONE

/*It will decode the file extn string*/
Status decode_secret_file_extn(DecodeInfo *decInfo);

/*It will skip the header part of the Stego file */
Status skip_header(FILE *fptr_stego_image);

/*It will decode the secret msg length*/
Status decode_secret_file_size(DecodeInfo *decInfo);

/*This is a generic function will be called for decoding any data from the image */
Status decode_image_to_data(int size, FILE *fptr_stego_image, FILE *fptr_output_file);

/*To decode the byte from the lsb of Stego data */
Status decode_lsb_to_byte(char *data, char *image_buffer);

/*To decode the integer value from lsb of stego data */
Status decode_lsb_to_int(int* data, char *image_buffer); 

/*To decode the secret file msg and write in the output file */
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif

