#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"
#include <stdlib.h>

int flag =0; // For default output file name
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2]==NULL)
        return e_failure;
    else
    {
        char *ptr=strstr(argv[2],".bmp");  // checking if the stego file is a .bmp file or not
        if(ptr==NULL)
            return e_failure;

        if(strcmp(ptr,".bmp")!=0)
                return e_failure;
    }    
    if(argv[3]==NULL)
    {
        decInfo->output_file_fname="output"; // giving default file name
        flag=0; // Default file name is given
    }
    else
    {
        decInfo->output_file_fname=strtok(argv[3],"."); // storing the output file name
        flag=1; // output file was mentioned
    }

    decInfo->stego_image_fname=argv[2];     // pointing to the argv[2]  
    return e_success;    

}

/*Function to open file*/
Status decode_open_files(DecodeInfo *decInfo)
{
      // Stego Image file
    decInfo->fptr_stego_image=fopen(decInfo->stego_image_fname,"r");
  
    // Do Error handling
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }
    printf("Opened Stego.bmp file\n");
    return e_success;
}

/*Function used to skip the header part while decoding*/
Status skip_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image,54,SEEK_SET);
    return e_success;
}
/*Function used to decode the integer from the stego data*/
Status decode_lsb_to_int(int* data, char *image_buffer)
{
    int buff =0;
    for(int i=0;i<32;i++)
    {
        buff = buff<<1;                             // shifting bit by bit to store the complete imteger
        buff = buff | (image_buffer[i] & 1);           // shifting bit by bit to store the complete integer
    }
    *data=buff;
     return e_success;
}

/*Function used to decode the file size of the secret msg */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];

    if(fread(image_buffer,sizeof(image_buffer),1,decInfo->fptr_stego_image)!=1)  // we are reading 32 bytes of data from stego file to decode the size(int)
        return e_failure;

    if(decode_lsb_to_int(&decInfo->output_file_extn_size,image_buffer)== e_failure)   // this will decode the integer value from the 32 bits of the stego data
        return e_failure;   
    
    return e_success;

}

// generic function used to get data from the encoded image file
Status decode_image_to_data( int size, FILE *fptr_stego_image, FILE *fptr_output_file)
{
    for( int i=0;i<size;i++)     
    {
        char data;
        char image_buffer[8];                                             // this will hold the 8 bytes we read from the src file at a time
        if(fread(image_buffer,sizeof(image_buffer),1,fptr_stego_image)!=1)          // read 8 byte of data from src file
                return e_failure;
   
        decode_lsb_to_byte(&data,image_buffer);                         // calling this function to encode one byte to lsb of src data
        if(fwrite(&data,sizeof(char),1,fptr_output_file)!=1)       // write 8 byte of data of image buffer into stego file
                return e_failure;
    }
    return e_success;

}

// to decode the lsb to byte
Status decode_lsb_to_byte(char *data, char *image_buffer)
{
    char buff = 0;
    for(int i=0;i<8;i++)
    {
        buff = buff<<1;                      // shifting bit by bit to store the complete character
        buff = buff | (image_buffer[i] & 1); // extracting the last bit from the image buffer byte and storing in data        
    }
    *data=buff;
    return e_success;
}

// decode the file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char *ptr= malloc(decInfo->output_file_extn_size+1);
    for(int i=0;i<decInfo->output_file_extn_size;i++)
    {
        char image_buffer[8];
        if(fread(image_buffer,sizeof(char)*8,1,decInfo->fptr_stego_image)!=1) // reading extn size of data and storing to char* output_extn
            return e_failure;

        if(decode_lsb_to_byte(&ptr[i],image_buffer)==e_failure)
            return e_failure;
           
    } 
    
    ptr[decInfo->output_file_extn_size]='\0'; // storing the null character at the end of the extension for concatenation
    decInfo->output_file_extn=ptr;

    // forming the outfile file name and opening of the file
    char *output_file= malloc(strlen(decInfo->output_file_fname)+decInfo->output_file_extn_size+1);
    strcpy(output_file,decInfo->output_file_fname);
    strcat(output_file,decInfo->output_file_extn); // concatenating both the parts

    decInfo->output_file_fname=output_file;

    if(flag==0)
    {
        printf("Output file not mentioned. Creating output.txt as default\n");
        printf("Opened Output.txt\n");
    }
    else
    {
        printf("Output file was mentioned\n");
        printf("Opening %s file\n",decInfo->output_file_fname);
    }
   
    decInfo->fptr_output_file=fopen(decInfo->output_file_fname,"w");
    printf("Done. Opened all required files\n");
    
    if(decInfo->fptr_output_file==NULL)
        return e_failure;

    return e_success; 
}

/*Function to decode the magic string*/
Status decode_MAGIC_STRING(const char *password,int size, DecodeInfo *decInfo)
{
    char data[size+1];
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        if(fread(image_buffer,sizeof(char)*8,1,decInfo->fptr_stego_image)!=1) // reading size bytes
            return e_failure;
        decode_lsb_to_byte(&data[i],image_buffer); 
    } 
    data[size]='\0';                      // appending null character at the end of the string
        
        if(strcmp(password,data)!=0)
        { 
            printf("Entered Magic String did not match with the encoded Magic String\n");
            return e_failure;
        }

    return e_success;
}

// To decode the secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    if(fread(image_buffer,sizeof(int)*8,1,decInfo->fptr_stego_image)!=1)        // reading the encoded secret file size from stego and collecting in image_buffer
        return e_failure;
    if(decode_lsb_to_int(&decInfo->output_file_size,image_buffer)== e_failure)   // this will decode the integer value from the 32 bits of the stego data and save the ouput file size
        return e_failure; 
    return e_success;    
}

//Function to decode the secret msg and write the decoded msg in the output file
Status decode_secret_file_data(DecodeInfo *decInfo)
{
        if(decode_image_to_data(decInfo->output_file_size, decInfo->fptr_stego_image, decInfo->fptr_output_file)==e_failure)
            return e_failure;
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    char password[2];

    printf("##...Decoding Procedure started...##");
    printf("Opening required files\n");
    if(decode_open_files(decInfo)==e_failure)
        return e_failure;
    if(skip_header(decInfo->fptr_stego_image)==e_failure)
        return e_failure;

    printf("Enter the Magic String password\n");
    scanf("%s",password);

    printf("Decoding Magic String Signature\n");
    if(decode_MAGIC_STRING(password,2,decInfo)==e_failure)
        return e_failure;
    printf("Magic string has matched and verifed\n");
    printf("Done\n");

    printf("Decoding Output file Extension size\n");
    if(decode_secret_file_extn_size(decInfo)==e_failure)
        return e_failure;
    printf("Done\n");

    printf("Decoding Output file Extension \n");
    if(decode_secret_file_extn(decInfo)==e_failure)
        return e_failure;
    printf("Done\n");

    printf("Decoding secret file size\n");
    if(decode_secret_file_size(decInfo)==e_failure)
        return e_failure;
    printf("Done\n");

    printf("Decoding the secret data\n");
    if(decode_secret_file_data(decInfo)==e_failure)
        return e_failure;
    printf("Done\n");    

    return e_success;

}