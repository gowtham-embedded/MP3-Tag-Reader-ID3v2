#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_help(void);
void view_mp3_tags(const char *filename);
void edit_mp3_tag(const char *filename, const char *option, const char *new_text);
int convert_big_to_little(const unsigned char *size_bytes);
void convert_little_to_big(int size, unsigned char *size_bytes);

#endif