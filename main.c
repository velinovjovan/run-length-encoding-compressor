#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(FILE *in, FILE *out) {
    int seen_char = fgetc(in);

    if (seen_char == EOF) {
        return;
    }

    int repeat_counter = 1;
    int next_char;

    while ((next_char = fgetc(in)) != EOF) {
        if (next_char == seen_char) {
            repeat_counter++;

            if (repeat_counter == 255) {
                fputc(seen_char, out);
                fputc(255, out);
                repeat_counter = 0;
            }

        }
        else {
            fputc(seen_char, out);
            fputc(repeat_counter, out);
            seen_char = next_char;
            repeat_counter = 1;
        }
    }

    fputc(seen_char, out);
    fputc(repeat_counter, out);

}

void decompress(FILE *in, FILE *out) {
    while (1) {
        int c = fgetc(in);
        if (c == EOF) break;

        int count = fgetc(in);
        if (count == EOF) break; //safe

        for (int i = 0; i < count; i++) {
            fputc(c, out);
        }
    }
}

int main(int argc, char *argv[]) {

    if (argc != 4) {
        printf("Usage: %s [compress/decompress] [input_file name] [output_file name]\n", argv[0]);
        exit(-1);
    }

    FILE *in = fopen(argv[2], "rb");

    if (in == NULL) {
        perror("Error: Cannot open input file.\n");
        exit(-1);
    }

    FILE *out = fopen(argv[3], "wb");

    if (out == NULL) {
        perror("Error : Cannot open output file.\n");
        fclose(in);
        exit(-1);
    }


    if (!strcmp(argv[1], "compress")) compress(in, out);
    else if (!strcmp(argv[1], "decompress")) decompress(in, out);
    else {
        printf("Unknown mode: %s\n", argv[1]);
        fclose(in);
        fclose(out);
        exit(-1);
    }

    fclose(in);
    fclose(out);

    return 0;
}
