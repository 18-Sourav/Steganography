#ifndef ENCODE_H
#define ENCODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _EncodeInfo
{
    /* Source Image info */
    char *src_image_fname; // filename
    FILE *fptr_src_image; // after opening file it will hold the address
    uint image_capacity;
    uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_fname; // secret file name
    FILE *fptr_secret;
    char *extn_secret_file;
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

    /* Stego Image Info */
    char *stego_image_fname; // filename of output file if passed or store the default name
    FILE *fptr_stego_image;

} EncodeInfo;


/* Encoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]); // to check whether encoding or decoding operation -- argv[1]...return type is operationtype enum

/* Read and validate Encode args from argv */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo); // validate the operation ... read how many args is passed...for encode -4 args...for decode 3 args...check file name as 3rd arg as .bmp file..

/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo); // call from main...all other functions are inside this ...all below functs

/* Get File pointers for i/p and o/p files */
Status open_files(EncodeInfo *encInfo); // open src file and secret file and output file 

/* check capacity */
Status check_capacity(EncodeInfo *encInfo); // check whether source file is atleast 8 times the secret file

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image); // (width * height * 3) that is present in the header of the source file

/* Get file size */
uint get_file_size(FILE *fptr); // use fseek to go to EOF and then use ftell to get the total file size

/* Copy bmp image header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image); // copy header of src file to outfut file in order to make stego/Output file as .bmp file

/* Store Magic String */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo); // read 16 bytes form src file then encode two character *and #

/* Encode secret file extenstion */
Status encode_secret_file_extn_size(int file_extn_size, EncodeInfo *encInfo);

/* Encode secret file extenstion */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo); // read 4 bytes of integer size to read the file extn size and encode 32 bytes(4 int size * 8 bytes for each byte)


/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo); // copy the secrect file size and encode by using 8 time of the size

/* Encode secret file data*/
Status encode_secret_file_data(EncodeInfo *encInfo); // copy secret file data

/* Encode function, which does the real encoding */
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image); //called inside magic string ...

/*Encode a integer value to lsb */
Status encode_int_to_lsb(int data, char *image_buffer); // encode the size of the file which is an integer value

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer); // encodes each byte....buffer have the 8 bytes ...and char data have the 1 byte of data which needs to be encoded

/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest); // copy the remaining file data that is meta data

#endif
