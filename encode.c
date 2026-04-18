#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
   // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}
// Secret file size 
uint get_file_size(FILE *fptr)
{
    uint size;
    fseek(fptr,0,SEEK_END);
    size= ftell(fptr);
    if(size!=0)
    {
        printf("Checking for Secret file size\n");
        printf("Done. Not Empty\n");
        return size;
    }
    else
    {
        printf("Secret file is empty\n");
    }
}


OperationType check_operation_type(char *argv[])
{
    
    if(strcmp(argv[1],"-e")==0)
        return e_encode;
    else if(strcmp(argv[1],"-d")==0)
        return e_decode;
    else  
        return e_unsupported;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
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
    	fprintf(stderr, "ERROR: Unable to open output file \n");

    	return e_failure;
    }

    // No failure return e_success
    printf("Opened beautiful.bmp\nSecret.txt\nstego_image.bmp\n");
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
   // check the argv[2] is .bmp or not
    char *str=strstr(argv[2], ".bmp");
    if(str==NULL || strcmp(str,".bmp"))
    {          
       fprintf(stderr,"Error: Source file is not a .bmp file\n");    
        return e_failure;  
    }
     encInfo->src_image_fname = argv[2];  
   
    // check the argv[3] is . extn or not
    if(strstr(argv[3], ".")!=NULL)
        encInfo->secret_fname=argv[3];
    
    else    
    {
        fprintf(stderr,"Error: Secret file is not a dot (.) file\n");
            return e_failure;
    }
    // check the argv[4] is .bmp file or not
    if(argv[4]!=NULL)
    {
         char *str=strstr(argv[4], ".bmp");
        if(str==NULL || strcmp(str,".bmp")!=0)  // checking whether it is matching exactly as .bmp
        {          
        fprintf(stderr,"Error: Output file is not a .bmp file\n");    
            return e_failure;  
        }
        encInfo->stego_image_fname=argv[4];
        printf("saved\n");
       
    }
    else
    { 
        printf("Output file not mentioned. Giving default output file name as stego_image.bmp\n");    
        encInfo->stego_image_fname= "stegoimage.bmp";    // giving a default name to output file  
    }
    
    return e_success;
}

// To check the capacity of the source file to encode the  secret file
Status check_capacity(EncodeInfo *encInfo)
{ 
    encInfo->size_secret_file= get_file_size(encInfo->fptr_secret); // secret file only msg size
    if(encInfo->size_secret_file==0)  // if the secret file is empty
        return e_failure;

    printf("Checking for beautiful.bmp capacity to handle Secret.txt\n");
    long int bmp_size = get_image_size_for_bmp(encInfo->fptr_src_image); // Source file size in bytes
    
    
    long req_secret_size = (encInfo->size_secret_file + (2+4+4+4))* 8; // 8 times the file size is required for encoding 
                                                                       // (2 byte-Magic String, 4 byte- file_extn_size, 4 byte- file extn(.txt), 4 byte- file data size )
    // checking capacity
    if(req_secret_size<=bmp_size)
    {
        printf("Done. Found Ok\n");
        return e_success;
    }
    else
    {
        fprintf(stderr,"ERROR: Source file size is smaller than the required secret file size\n");
        return e_failure;
    }

}

// to copy the first 54 bytes header to destination file (stego file) 
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
        if(fread(buffer,sizeof(buffer),1,fptr_src_image)!=1)  // at a time reading the whole header into the buffer
            return e_failure;
        
        if(fwrite(buffer,sizeof(buffer),1,fptr_dest_image)!=1)
            return e_failure;

    printf("Done\n");
    return e_success;
}

//to encode byte by byte to lsb of data
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        image_buffer[i]=image_buffer[i] & ~1;                        // clears the last bit of (i+1)th element in the array
        image_buffer[i]= image_buffer[i]|((data >> (7 - i)) & 1);    // merging the MSB of info with LSB of image buffer
    }
    return e_success;
}

// to encode the magic string with src file data
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // encode_data_to_image()
    int size = strlen(magic_string);                    // calculating the magic string length
    if(encode_data_to_image(magic_string,size,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)  // here we are calling this to encode the charcters of magic string byte by byte with src data
    {
        printf("Encoding of Magic String got failed\n");
        return e_failure;
    }
    
    return e_success;
}

// Generic function called for writing data from src to stego file
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    for( int i=0;i<size;i++)     
    {
        char image_buffer[8];                                             // this will hold the 8 bytes we read from the src file at a time
        if(fread(image_buffer,sizeof(image_buffer),1,fptr_src_image)!=1)          // read 8 byte of data from src file
                return e_failure;
   
        encode_byte_to_lsb(data[i],image_buffer);                         // calling this function to encode one byte to lsb of src data
        if(fwrite(image_buffer,sizeof(image_buffer),1,fptr_stego_image)!=1)       // write 8 byte of data of image buffer into stego file
                return e_failure;

    }
    return e_success;

}

// function when we want to encode a integer value with src data
Status encode_int_to_lsb(int data, char *image_buffer)
{
     for(int i=0;i<32;i++)
    {
        image_buffer[i]=image_buffer[i] & ~1;                            // clears the last bit of element in the image_buffer (i.e) src data
        image_buffer[i]= image_buffer[i]|((data>>(31-i))&1);             // merging the MSB of data with LSB of image buffer
    }
    return e_success;
}

// function to encode the file extn size 
Status encode_secret_file_extn_size(int file_extn_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    // read 32 bytes from the src file
    fread(image_buffer,sizeof(int),8,encInfo->fptr_src_image);          // we are reading 32 bytes of src data into image buffer
    if(encode_int_to_lsb(file_extn_size,image_buffer)==e_failure)       // we are calling this as we need to encode a integer value with src data
        return e_failure;
    if(fwrite(image_buffer, sizeof(char), 32, encInfo->fptr_stego_image) != 32)
        return e_failure;
        
     return e_success;   
}

// function to store the file extn string
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int size= strlen(encInfo->extn_secret_file);                       // Calculating the secret file extn length
    if(encode_data_to_image(file_extn,size, encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)  // calling to encode the secret file extn string to src data
        return e_failure;

    return e_success;
}

// to copy secret data with src data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        char secret_file_buffer;
        fread(&secret_file_buffer,sizeof(char),1,encInfo->fptr_secret);
        
        if(encode_data_to_image(&secret_file_buffer, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_failure)
            return e_failure;
    }
    return e_success;
}

// Function to copy the remaining data from src to stego file
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    // saving the current offset position of the src file pointer
    long pos = ftell(fptr_src);
    fseek(fptr_src,0,SEEK_END); // moving the pointer to the end of the file
    
    long total_src_length = ftell(fptr_src); // this gives the total length in bytes 

    long remain_src_length = total_src_length-pos; // the remaining bytes in the file
    fseek(fptr_src,pos,SEEK_SET); // bringing back the file pointer to original position

    
    for(int i=0;i<remain_src_length;i++)  // running the loop till EOF
    {
        char secret_file_buffer;
        //printf("Reading started\n");
        if(fread(&secret_file_buffer,sizeof(char),1,fptr_src)!=1)           
            return e_failure;
        
        //printf("Reading done\n");
        if(fwrite(&secret_file_buffer,sizeof(char),1,fptr_dest)!=1)
            return e_failure;    
        
   }
    return e_success;
}
// Encodes the secret file size
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    // read 32 bytes from the src file
    if((fread(image_buffer,sizeof(image_buffer),1,encInfo->fptr_src_image))!=1)   // we are reading 32 bytes of src data into image buffer
        return e_failure;                                                    
    if(encode_int_to_lsb(file_size,image_buffer)==e_failure)                      // we are calling this as we need to encode a integer value with src data
        return e_failure;
     if(fwrite(image_buffer, sizeof(image_buffer), 1, encInfo->fptr_stego_image) != 1)
        return e_failure;    

     return e_success;
}

// Encoding function that will be called in the main()
Status do_encoding(EncodeInfo *encInfo)
{
    // call open file function which will open all three files for the operation
    printf("Opening Required files\n");
    if(open_files(encInfo)==e_failure)       // encInfo is the pointer which contains the address of the structure member
        return e_failure;
    printf("Done\n");
    printf("###...Encoding Procedure Started...##\n");

    // checking the source file capacity to encode the secret message    
    if(check_capacity(encInfo)==e_failure) 
        return e_failure;

    // rewinding the source file pointer to beginning as it was at 26th pos while size calculation    
    rewind(encInfo->fptr_src_image); 
    rewind(encInfo->fptr_secret);   

    printf("Copying Image header\n");
    // copying the first 54 bytes to destination file as the header to make it as the .bmp file
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image)==e_failure) 
        return e_failure;    
   
    printf("Encoding Magic string signature\n");
    // encoding the magic string into the stego file    
    if(encode_magic_string(MAGIC_STRING,encInfo)==e_failure)
        return e_failure;
    printf("Done\n");    
    

    // Calculating the secret file extn size    
    encInfo->extn_secret_file=strstr(encInfo->secret_fname,".");      // fetching the address of the starting of the extension
    int file_extn_size = strlen(encInfo->extn_secret_file);                     // Calculating the length of the extension

    // encoding the secret file extension size into the stego file
    if(encode_secret_file_extn_size(file_extn_size,encInfo)==e_failure)    
        return e_failure;
    
    
    printf("Encoding Secret file extn\n");
    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)==e_failure) 
        return e_failure;
    printf("Done\n");

    printf("Encoding Secret file size\n");
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_failure)
        return e_failure;
    printf("Done\n");    

    printf("Encoding Secret file data\n");
    if(encode_secret_file_data(encInfo)==e_failure)
        return e_failure;    
    printf("Done\n");

    printf("Copying Remaining data\n");
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
        return e_failure;
    printf("Done\n");

    return e_success;
}

    
