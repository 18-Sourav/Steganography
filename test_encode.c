#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    uint img_size;

    if(argc>=3)  // Checking the entered argument count 
    {
        int ret = check_operation_type(argv);

        if (ret == e_encode)
        { 
            if(argc>=4)// arg count is checked
            {
                if(read_and_validate_encode_args(argv, &encInfo)== e_failure)
                {
                    printf("Invalid Argument(s)\n");
                    printf("Encoding : ./lsb_steg -e <.bmp file> <. file> [output file]\n");
                    return e_failure;
                }
                if(do_encoding(&encInfo)== e_failure)
                    return e_failure;
                printf("##...Encoding done Successfully...##\n");    
            }
            else
            {
                printf("Invalid Argument(s)\n");
                printf("Encoding : ./lsb_steg -e <.bmp file> <. file> [output file]\n");
                return e_failure;   
            }
        }   
        else if(ret == e_decode)
        {
            if(read_and_validate_decode_args(argv, &decInfo)==e_failure)
            {
                printf("Invalid Argument(s)\n");
                printf("Decoding : ./lsb_steg -d <.bmp file> [output file]\n");
                    return e_failure;
            }
            if(do_decoding(&decInfo)==e_failure)
            {
                printf("Decoding Operation Failed\n");
                return e_failure;
            }       
            printf("##...Decoding Done Successfully...##\n");
        }

    }
    else
    {
        printf("Invalid\n");
        printf("Encoding : ./lsb_steg -e <.bmp file> <. file> [output file]\n");
        printf("Decoding : ./lsb_steg -d <.bmp file> [output file]\n");
    }
    
    return 0;
}

