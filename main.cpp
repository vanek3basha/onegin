#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

//hello

int compare_str(const void *a, const void *b);

int main()
{
    FILE* onegin_file = NULL;
    const char *onegin = "onegin.txt";
    struct stat file_stat;
    long long size_onegin = 0;
    char* delitel_strok_ptr = NULL;
    size_t num_of_str = 1;
    size_t i = 0;

    if (stat(onegin, &file_stat) == 0)
    {
        size_onegin = (long long) file_stat.st_size;
    }
    else
    {
        perror("Ошибка при получении статистики файла");

        return -1;
    }

    printf("size is %lld\n", size_onegin);

    char* massive_buffer = (char*)calloc((size_t)size_onegin + 1, sizeof(char));

    // massive_buffer[size_onegin + 1] = '\0';
    
    onegin_file = fopen("onegin.txt", "a+");

    fread( massive_buffer,  sizeof(char), (size_t)size_onegin, onegin_file);

    fclose(onegin_file);

    // printf("%s", massive_buffer);

    delitel_strok_ptr = strchr( massive_buffer, '\n');

    while( delitel_strok_ptr != NULL)
    {
        delitel_strok_ptr = strchr(delitel_strok_ptr + 1, '\n');

        num_of_str = num_of_str + 1;
    }

    // printf("num of str = %ld\n", n);
    
    char** text_onegin_str = (char**)calloc(num_of_str + 1, sizeof(char*));
    
    text_onegin_str[0] = massive_buffer;
    while( (i+1) != num_of_str )
    {
        i = i + 1;
        text_onegin_str[i] = strchr(text_onegin_str[i-1] , '\n') + 1 ;
        if( text_onegin_str[i] == NULL)
        {
            break;
        }
        // printf("ASCII: %d, '%c'\n", *(text_onegin_str[i]), *(text_onegin_str[i]));
        *(text_onegin_str[i] - 1 ) = '\0';
    }
    // printf("%p %p\n", text_onegin_str[1], massive_buffer);
    for (int j = 0; j < num_of_str; j++) {
        // printf("> '%s'\n\n",text_onegin_str[j]);
    }

    // for(i=0; i<num_of_str; i++)
    // {
    //     //hello\0world\n

    //     char* ptr_obrezanie = strdup(text_onegin_str[i]);
    //     *(strchr(ptr_obrezanie, '\n')) = '\0';
    //     //printf("%s", ptr_obrezanie);                        
    //     text_onegin_str[i] = strdup(ptr_obrezanie);
    //     free(ptr_obrezanie);
    // }
    qsort(text_onegin_str, num_of_str + 1, sizeof(char*), compare_str);
    for (i=0; i < num_of_str; )
    {
        // printf("%s\n", text_onegin_str[i]);
        i = i + 1;
        // printf( "i = %ld\n", i);
    }
    free(massive_buffer);
    free(text_onegin_str);
}

int compare_str(const void *a, const void *b) 
{
    const char *str_a = (const char *)a;
    const char *str_b = (const char *)b;

    // printf("---------\n");
    printf("1> %s\n", str_a);
    // printf("2> %s\n", str_b);
    int res = strcmp(str_a, str_b);
    // printf("res = %d\n", res);
    
    
    return res;
}