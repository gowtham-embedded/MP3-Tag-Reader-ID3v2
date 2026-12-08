#include "mp3.h"

void print_help(void) {
    printf("\n=================== MP3 TAG READER & EDITOR ===================\n");
    printf("Usage:\n");
    printf("  View Tags : ./a.out -v <file.mp3>\n");
    printf("  Edit Tags : ./a.out -e <file.mp3> <option> <new_value>\n\n");
    printf("Edit Options:\n");
    printf("  -t        Modify Title (TIT2)\n");
    printf("  -A        Modify Artist (TPE1)\n");
    printf("  -a        Modify Album (TALB)\n");
    printf("  -y        Modify Year (TYER)\n");
    printf("  -c        Modify Genre (TCON)\n");
    printf("  -C        Modify Comment (COMM)\n");
    printf("===============================================================\n");
}

int main(int argc, char *argv[]) {
    // Input Validation: Check minimum argument count
    if (argc < 2) {
        printf("Error: Insufficient arguments provided[cite: 1].\n");
        print_help();
        return 1;
    }

    // Help Mode
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_help();
        return 0;
    }

    // View Mode: ./mp3_tag -v sample.mp3
    if (strcmp(argv[1], "-v") == 0) {
        if (argc < 3) {
            printf("Error: MP3 file name is missing.\n");
            print_help();
            return 1;
        }
        view_mp3_tags(argv[2]);
    }
    // Edit Mode: ./mp3_tag -e sample.mp3 -t New Title
    else if (strcmp(argv[1], "-e") == 0) {
        if (argc < 5) {
            printf("Error: Incomplete arguments for edit mode.\n");
            print_help();
            return 1;
        }

        const char *filename = argv[2];
        const char *option = argv[3];

        // Validate option flag input
        if (strcmp(option, "-t") != 0 && strcmp(option, "-A") != 0 &&
            strcmp(option, "-a") != 0 && strcmp(option, "-y") != 0 &&
            strcmp(option, "-c") != 0 && strcmp(option, "-C") != 0) {
            printf("Error: Invalid edit option '%s' passed.\n", option);
            print_help();
            return 1;
        }

        // Combine all trailing words into a single string (handles spaces safely)
        char new_text[512] = "";
        for (int i = 4; i < argc; i++) {
            strcat(new_text, argv[i]);
            if (i < argc - 1) {
                strcat(new_text, " ");
            }
        }

        edit_mp3_tag(filename, option, new_text);
    } else {
        printf("Error: Unknown option '%s' passed.\n", argv[1]);
        print_help();
        return 1;
    }

    return 0;
}