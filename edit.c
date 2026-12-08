#include "mp3.h"

// Converts normal integer size to Big-Endian bytes for ID3v2
void convert_little_to_big(int size, unsigned char *size_bytes) {
    size_bytes[0] = (size >> 21) & 0x7F;
    size_bytes[1] = (size >> 14) & 0x7F;
    size_bytes[2] = (size >> 7) & 0x7F;
    size_bytes[3] = size & 0x7F;
}

// Safely edits a specific tag using a temporary file
void edit_mp3_tag(const char *filename, const char *option, const char *new_text) {
    char target_id[5];
    
    // Match terminal flag to the 4-character ID3 frame name
    if (strcmp(option, "-t") == 0) strcpy(target_id, "TIT2");      // Title
    else if (strcmp(option, "-A") == 0) strcpy(target_id, "TPE1"); // Artist
    else if (strcmp(option, "-a") == 0) strcpy(target_id, "TALB"); // Album
    else if (strcmp(option, "-y") == 0) strcpy(target_id, "TYER"); // Year
    else if (strcmp(option, "-c") == 0) strcpy(target_id, "TCON"); // Genre
    else if (strcmp(option, "-C") == 0) strcpy(target_id, "COMM"); // Comment
    else {
        printf("Error: Invalid edit flag.\n");
        return;
    }

    // Open original MP3 file for reading
    FILE *src = fopen(filename, "rb");
    if (src == NULL) {
        perror("Error opening source MP3 file");
        return;
    }

    // Check if valid "ID3" file signature exists
    char header_sig[3];
    if (fread(header_sig, 1, 3, src) != 3 || strncmp(header_sig, "ID3", 3) != 0) {
        printf("Error: Not a valid MP3 file or ID3 tag missing.\n");
        fclose(src);
        return;
    }
    rewind(src);

    // Create a temporary file to safely write changes
    FILE *temp = fopen("temp.mp3", "wb");
    if (temp == NULL) {
        perror("Error creating temporary file");
        fclose(src);
        return;
    }

    // Copy the 10-byte ID3 header over to the temp file
    unsigned char header[10];
    fread(header, 1, 10, src);
    fwrite(header, 1, 10, temp);

    char frame_id[5];
    unsigned char size_bytes[4];
    unsigned char flags[2];

    // Loop through the tag frames
    for (int i = 0; i < 6; i++) {
        if (fread(frame_id, 1, 4, src) != 4) break;
        frame_id[4] = '\0';
        if (frame_id[0] == '\0') break;

        // Read and convert frame size
        if (fread(size_bytes, 1, 4, src) != 4) break;
        int old_size = convert_big_to_little(size_bytes);

        // Read frame flags
        if (fread(flags, 1, 2, src) != 2) break;

        // If this is the tag we want to change
        if (strcmp(frame_id, target_id) == 0) {
            int new_size = strlen(new_text) + 1;
            unsigned char new_size_bytes[4];
            convert_little_to_big(new_size, new_size_bytes);

            // Write new frame header, size, flags, and text data
            fwrite(frame_id, 1, 4, temp);
            fwrite(new_size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            unsigned char encoding = 0x00;
            fwrite(&encoding, 1, 1, temp);
            fwrite(new_text, 1, strlen(new_text), temp);

            // Skip past the old frame in the source file
            fseek(src, old_size, SEEK_CUR);
        } else {
            // Otherwise, copy the old frame as-is
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            char *data = (char *)malloc(old_size);
            if (data != NULL) {
                fread(data, 1, old_size, src);
                fwrite(data, 1, old_size, temp);
                free(data);
            } else {
                perror("Memory allocation failed");
                break;
            }
        }
    }

    // Copy the rest of the audio music data to the temp file
    char buffer[1024];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes_read, temp);
    }

    // Close both files
    fclose(src);
    fclose(temp);

    // Replace original file with the modified temp file
    if (remove(filename) != 0 || rename("temp.mp3", filename) != 0) {
        perror("Error replacing original file");
        return;
    }

    printf("Success: Tag updated successfully for %s\n", filename);
}