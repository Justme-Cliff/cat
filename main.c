#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Holds the file paths we pulled off the command line
typedef struct arguments{
    char **files;
    unsigned int files_count;
}arguments;

typedef char * string;

// Walk through argv and collect the file arguments (skipping argv[0], the program name)
void parse_arguments(int argc, char **argv, arguments *args){
    args->files = malloc(argc * sizeof(char *));
    int index = 0;
    for (int i = 1; i < argc; i++){
        // --help just prints usage and bails out
        if (strcmp(argv[i], "--help") == 0){
            printf("./main <files> [--help]\n");
            exit(0);
        }else{
            args->files[index] = argv[i];
            index += 1;
        }
    }
    args->files_count = index;
}

#define MAX_LEN 128

// Read the whole file at `path` into a freshly allocated buffer.
// Returns the number of bytes read; the caller owns *buffer and must free it.
int read_file(char *path, char **buffer){
    int tmp_capacity = MAX_LEN;
    char *tmp = malloc(tmp_capacity * sizeof(char));

    if (tmp == NULL){
        perror ("malloc failed");
        exit(1);
    }
    int tmp_size = 0;
    FILE *f = fopen(path, "r");
    if (f == NULL){
        perror("fopen failed");
        exit(1);
    }
    int size = 0;
    do{
        // Make sure there's room for another chunk before reading
        if(tmp_size + MAX_LEN >= tmp_capacity){
            tmp_capacity *= 2;
            tmp = realloc(tmp, tmp_capacity * sizeof(char));
            if (tmp == NULL){
                perror("realloc failed");
                exit(1);
            }
        }
        size = fread(tmp + tmp_size, sizeof(char), MAX_LEN, f);
        tmp_size += size;
    }while (size > 0);

    fclose(f);

    tmp[tmp_size] = '\0';  // null-terminate so it's safe to treat as a string
    *buffer = tmp;
    return tmp_size;
}

int main(int argc, char **argv)
{
    arguments args = {0};
    parse_arguments(argc, argv, &args);

    // Read each file and append its contents onto one big buffer
    char *buffer = NULL;
    int buffer_size = 0;
    for (int i = 0; i < args.files_count; i++){
        char *content = NULL;
        int size = read_file(args.files[i], &content);
        buffer = realloc(buffer, buffer_size + size + 1);
        memcpy(buffer + buffer_size, content, size);
        buffer_size += size;
        buffer[buffer_size] = '\0';
        free(content);
    }

    // fwrite instead of printf so raw bytes (e.g. NULs) pass through untouched
    fwrite(buffer, sizeof(char), buffer_size, stdout);

    free(buffer);
    free(args.files);
    return 0;
}