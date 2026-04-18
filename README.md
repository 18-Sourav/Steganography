# 🖼️ LSB Steganography in BMP Images

## 📌 Overview
This project implements **steganography using the Least Significant Bit (LSB) technique** to hide and extract secret data within **BMP image files**.

- **Encoding (-e):** Hide a secret file inside a BMP image  
- **Decoding (-d):** Extract the hidden data from the stego image  

---

## 🧠 How It Works

The Least Significant Bit (LSB) of each byte in the image is modified to store secret data.

- 1 byte (8 bits) of secret data → stored in **8 bytes of image**
- Minimal visual distortion in the image

---

## 📂 Project Structure
├── `beautiful.bmp` # Input BMP image
├── `stego_image.bmp` # Output encoded BMP image
├── `secret.txt` # Input secret file
├── `output.txt` # Decoded output file
├── `lsb_steg` # Compiled executable
│
├── `encode.c` # Encoding logic
├── `decode.c` # Decoding logic
│
├── `encode.h` # Encoding declarations
├── `decode.h` # Decoding declarations
├── `common.h` # Shared macros/constants
├── `types.h` # Custom data types
│
├── `test_encode.c` # Entry point
└── `README.md` # Documentation
---

## System Requirements
- GCC or compatible C compiler
- Unix-like environment (Linux / WSL / macOS recommended)

---

## Build Instructions

Compile all source files using:

-bash
"gcc *.c -o lsb_steg"


🚀 **Usage**

`🔐 Encoding (Hide Data)`
./lsb_steg -e <source.bmp> <secret_file> [output.bmp]

Example:
./lsb_steg -e <beautiful.bmp> <secret.txt> <stego_image.bmp>

If output file is not provided, default:
<stego_image.bmp>

`🔓 Decoding (Extract Data)`
./lsb_steg -d <stego.bmp> [output_file]

Example:
./lsb_steg -d <stego_image.bmp> [output]


## How It Works

`🔄 Encoding Workflow`
1. Validate input arguments
2. Open files (source, secret, output)
3. Check image capacity
4. Copy BMP header (54 bytes)
5. Encode:
    i.   Magic string (authentication)
    ii.  File extension size
    iii. File extension
    iv.  Secret file size
    v.   Secret file data
    vi.  Copy remaining image data

`🔄 Decoding Workflow`
1. Open stego image
2. Skip BMP header
3. Verify magic string
4. Decode:
    i.   File extension size
    ii.  File extension
    iii. Secret file size
    iv.  Secret data
5. Write output file    


`⚠️ Important Notes`
- Only .bmp files are supported
- Secret file must not be empty
- Image must have sufficient capacity


`✅ Features`
✔ Supports any file type
✔ Lossless image quality
✔ Password-protected decoding
✔ Automatic file handling

`👨‍💻 Author`
Developed as part of learning file handling, bit manipulation, and steganography in C.