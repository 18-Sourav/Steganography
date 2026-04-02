#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    uint img_size;

    int ret = check_operation_type(argv);

    if (ret == e_encode)
    { 
        if(argc>=4)// arg count is checked
        {
            if(read_and_validate_encode_args(argv, &encInfo)== e_failure)
                return e_failure;
            if(do_encoding(&encInfo)== e_failure)
                return e_failure;
        }
            printf("Encoding operation Completed\n");
    }
    return 0;
}

