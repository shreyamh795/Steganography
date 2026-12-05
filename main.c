/*Documentation

Name: Shreya Mahantesh Harkangi

Student ID: 26018_230

Batch ID: 26018D

Date: 28/10/2026

Description:

This project is used to hide secret file information inside a BMP
image using Steganography.

The program supports two operations: Encoding and Decoding.

Encoding hides a secret file inside the source BMP image by
modifying the Least Significant Bits (LSB) of image bytes.

Decoding extracts the hidden secret file from the encoded BMP
image and saves it into a separate output file.

The program uses a magic string to identify whether the image
contains hidden data.

It also stores and retrieves the secret file extension, file size
and file data.


main() - Starting point of the program.
         It checks the command line arguments and calls the
         required encoding or decoding function.

check_operation_type() - Identifies the operation requested by the user.
                         It returns e_encode for encoding,
                         e_decode for decoding and
                         e_unsupported for invalid operations.


ENCODING FUNCTIONS:

read_and_validate_encode_args() - Validates the source BMP image,secret file and output image arguments.

open_files() - Opens the source image, secret file and output stego image.

get_image_size_for_bmp() - Reads the width and height of the BMP image and calculates its image capacity.

get_file_size() - Finds the size of the secret file in bytes.

check_capacity() - Checks whether the source image has enough capacity to store the secret file.

copy_bmp_header() - Copies the 54-byte BMP header from the source image to the output image.

encode_magic_string() - Stores the magic string in the LSBs of the image bytes.

encode_secret_file_extn_size() - Encodes the size of the secret file extension.

encode_secret_file_extn() - Encodes the secret file extension into the image.

encode_secret_file_size() - Encodes the size of the secret file.

encode_secret_file_data() - Reads the secret file data and hide it inside the image.

encode_byte_to_lsb() - Encodes one character into the LSBs of eight image bytes.

encode_size_to_lsb() - Encodes an integer into the LSBs of 32 image bytes.

copy_remaining_img_data() - Copies the remaining image bytes into the output image.

do_encoding() - Controls the complete encoding process by calling the required encoding functions.


DECODING FUNCTIONS:

read_and_validate_decode_args() - Validates the stego image and output file arguments.

open_decode_files() - Opens the encoded BMP image for reading.

check_magic_string() - Extracts and verifies the magic string to check whether the image is encoded.

decode_secret_file_extn_size() - Extracts the size of the hidden file extension.

decode_secret_file_extn() - Extracts the hidden file extension.

decode_secret_file_size() - Extracts the original secret file size.

decode_secret_file_data() - Extracts the hidden file data and writes it into the output file.

decode_byte_from_lsb() - Extracts one character from the LSBs of eight image bytes.

decode_size_from_lsb() - Extracts an integer from the LSBs of 32 image bytes.

do_decoding() - Controls the complete decoding process and saves the recovered secret file.


COMMON FILES:

MAGIC_STRING - A predefined string "#*" used to identify an encoded image.

Status - An enumeration used to indicate e_success or e_failure.

OperationType - An enumeration used to identify encoding,decoding or an unsupported operation.

EncodeInfo - A structure that stores encoding-related file pointers, file names, image capacity and file details.

DecodeInfo - A structure that stores decoding-related file pointers, file names, extension and file size.


SAMPLE INPUT:

1. Encoding:

./a.out -e beautiful.bmp secret.txt stego_image.bmp

2. Decoding:

./a.out -d stego_image.bmp recovered_secret.txt


SAMPLE OUTPUT:

1. Encoding:

STATUS -> You opted for Encoding!!!

STATUS -> Third File is Creating by Default File

STATUS -> Read and Validated Successfully!!!

STATUS -> Source Image Opened Successfully!!!

STATUS -> Secret File Opened Successfully!!!

STATUS -> Destination File Opened Successfully!!!

STATUS -> File Capacity has been calculated Successfully!!!

STATUS -> Successfully Copied Header File!!!

STATUS -> Successfully Encoded Magic String!!!

STATUS -> Extension of File Size is Successfully Encoded!!!

STATUS -> Secret File Extension Successfully Encoded!!!

STATUS -> Secret File Size is Encoded SuccessFully!!!

STATUS -> Secret Data Is Encoded Successfully!!!

STATUS -> Remaining Data Copied Successfuly!!!

2. Decoding:

STATUS -> You opted for Decoding!!!

STATUS -> Third File is Creating by Default!!!
STATUS -> Read and Validated Successfully!!!

STATUS -> Source File Opened Successfully!!!
Enter the magic string
#*
STATUS -> Magic String Decoded Successfully!!!
STATUS -> Secret File Extension Size Decoded Successfully!!!
.txt
STATUS -> Secret File Extension Decoded Successfully!!!
STATUS -> Secret File Size is Succesfully Decoded!!!
decoded.txt
Successfully Opened
STATUS -> Secret Data Successfully Stroed In Output File
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char *argv[])
{

    int op_type = check_operation_type(argv[1]);
    // Check op_type == e_encode or not
    // Yes -> Start Our Encoding part, No-> STEP 3
    if (op_type == e_encode)
    {
        if (argc > 3)
        {
            
            printf("STATUS -> You opted for Encoding!!!\n\n");
            
            // Creating structure variable
            EncodeInfo encInfo;
            if (read_and_validate_encode_args(argv, &encInfo) == e_success)
            {
                // Proceed to next
                // call function do_encoding
                
                printf("STATUS -> Read and Validated Successfully!!!\n\n");
                do_encoding(&encInfo);
            }
            else    
            {
                
                printf("STATUS -> ERROR: Read and Validation Failed!!!\n\n");
                return 0;
            }
        }
        else
        {
            
            printf("INFO : Please Pass Valid Arguments.\n");
            
            printf("INFO : Encoding - minimum 4 Arguments\n");
            
            printf("INFO : Decoding - minimum 3 Arguments\n");
            
            return 0;
        }
    }

    // Check op_type is e_decode or not
    // Yes-> Start decoding part,
    else if (op_type == e_decode)
    {
        if (argc > 2)
        {
            printf("STATUS -> You opted for Decoding!!!\n\n");
            // Creating structures variable
            DecodeInfo decoInfo;
            if (read_and_validate_decode_args(argv, &decoInfo) == e_success)
            {
                // Poceed to next
                // call function do_decoding()
                
                printf("STATUS -> Read and Validated Successfully!!!\n\n");
                do_decoding(&decoInfo);
            }
            else
            {
                
                printf("STATUS -> ERROR: Read and Validation Failed!!!\n\n");
                return 0;
            }
        }
        else
        {
            
            printf("INFO : Please Pass Valid Arguments.\n");
            
            printf("INFO : Encoding - minimum 4 Arguments\n");
            
            printf("INFO : Decoding - minimum 3 Arguments\n");
            
            return 0;
        }
    }
    // Print the error message and terminate the program (return e_failure)
    else
    {
        
        printf("STATUS -> ERROR: ENTER VALID COMMAND\n\n");
        return 0;
    }
}




