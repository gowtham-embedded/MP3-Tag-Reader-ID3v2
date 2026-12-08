#include "mp3.h"

int convert_big_to_little(const unsigned char *size_bytes) {
    return ((size_bytes[0] & 0x7F) << 21) |
           ((size_bytes[1] & 0x7F) << 14) |
           ((size_bytes[2] & 0x7F) << 7)  |
           (size_bytes[3] & 0x7F);
}

void view_mp3_tags(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening MP3 file");
        return;
    }

    // Verify ID3 signature header
    char header_sig[3];
    if (fread(header_sig, 1, 3, fp) != 3 || strncmp(header_sig, "ID3", 3) != 0) {
        printf("Error: Not a valid MP3 file or ID3 header missing[cite: 1].\n");
        fclose(fp);
        return;
    }

    // Skip remainder of 10-byte ID3 header
    fseek(fp, 7, SEEK_CUR);

    char frame_id[5];
    unsigned char size_bytes[4];
    char view_buffer[256];

    printf("\n----------------------------------------\n");
    printf("Viewing Tags for: %s\n", filename);
    printf("----------------------------------------\n");

    for (int i = 0; i < 6; i++) {
        if (fread(frame_id, 1, 4, fp) != 4) break;
        frame_id[4] = '\0';

        if (frame_id[0] == '\0') break;

        if (fread(size_bytes, 1, 4, fp) != 4) break;
        int frame_size = convert_big_to_little(size_bytes);

        fseek(fp, 2, SEEK_CUR); // Skip flags

        if (frame_size > 1 && frame_size < (int)sizeof(view_buffer)) {
            int bytes_to_read = frame_size - 1;
            fseek(fp, 1, SEEK_CUR); // Skip encoding byte
            
            memset(view_buffer, 0, sizeof(view_buffer));
            size_t read_len = fread(view_buffer, 1, bytes_to_read, fp);
            view_buffer[read_len < sizeof(view_buffer) ? read_len : sizeof(view_buffer) - 1] = '\0';

            if (strcmp(frame_id, "TIT2") == 0)
                printf("Title     : %s\n", view_buffer);
            else if (strcmp(frame_id, "TPE1") == 0)
                printf("Artist    : %s\n", view_buffer);
            else if (strcmp(frame_id, "TALB") == 0)
                printf("Album     : %s\n", view_buffer);
            else if (strcmp(frame_id, "TYER") == 0 || strcmp(frame_id, "TDRC") == 0)
                printf("Year      : %s\n", view_buffer);
            else if (strcmp(frame_id, "TCON") == 0)
                printf("Genre     : %s\n", view_buffer);
            else if (strcmp(frame_id, "COMM") == 0)
                printf("Comment   : %s\n", view_buffer);
        } else {
            fseek(fp, frame_size, SEEK_CUR);
        }
    }
    printf("----------------------------------------\n");
    fclose(fp);
}