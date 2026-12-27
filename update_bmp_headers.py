import struct
import sys

def update_bmp_headers(input_file, output_file):
    # Open the input BMP file in binary read mode
    with open(input_file, 'rb') as f:
        # Read the BMP header
        header = f.read(54)  # Standard BMP header size is 54 bytes

        # Extract header fields
        bfType = header[0:2]
        if bfType != b'BM':
            print(f"Error: {input_file} is not a valid BMP file.")
            sys.exit(1)

        bfOffBits = struct.unpack('<I', header[10:14])[0]
        biBitCount = struct.unpack('<H', header[28:30])[0]
        biCompression = struct.unpack('<I', header[30:34])[0]

        # Update header fields to new values
        new_bfType = b'\x4d\x42'  # 0x4d42
        new_bfOffBits = struct.pack('<I', 0x36)  # 0x36
        new_biBitCount = struct.pack('<H', 0x18)  # 0x18
        new_biCompression = struct.pack('<I', 0)  # 0

        # Write updated header and the rest of the image data to output file
        with open(output_file, 'wb') as f_out:
            # Write the new header
            f_out.write(new_bfType + header[2:10] + new_bfOffBits + header[14:28] + new_biBitCount + new_b)
