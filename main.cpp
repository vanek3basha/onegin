#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <ctype.h>

//hello

int compare_str(const void *a, const void *b);

int strcmp_for_onegin(const char *s1, const char *s2);

struct size_plus_strochka
{
    size_t* size_str;
    char* text_onegin_str;
};

int main()
{
    FILE* onegin_file = NULL;
    FILE* out_file = NULL;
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

    // printf("size is %lld\n", size_onegin);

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
    
    struct size_plus_strochka* massive_ptr_of_struct = (struct size_plus_strochka*)calloc(num_of_str + 1, sizeof(char*));
    
    massive_ptr_of_struct->text_onegin_str[0] = *massive_buffer;
    while( (i+1) != num_of_str )
    {
        i = i + 1;
        massive_ptr_of_struct->text_onegin_str[i] = *strchr(&(massive_ptr_of_struct->text_onegin_str[i-1]) , '\n') + 1 ;
        if  ((massive_ptr_of_struct->text_onegin_str[i]) == NULL)
        {
            break;
        }
        // printf("ASCII: %d, '%c'\n", *(text_onegin_str[i]), *(text_onegin_str[i]));
        *(&(massive_ptr_of_struct->text_onegin_str[i]) - 1 ) = '\0';
        massive_ptr_of_struct->size_str[i] = strlen(&massive_ptr_of_struct->text_onegin_str[i]);
    }
    // printf("%p %p\n", text_onegin_str[1], massive_buffer);
    for (size_t j = 0; j < num_of_str; j++) {
        // printf("> '%s'\n\n",text_onegin_str[j]);
    }

    out_file = fopen("out.txt", "a");
    // qsort(text_onegin_str, num_of_str, sizeof(char*), compare_str);
    // for (i=0; i < num_of_str; )
    // {
    //     // printf("%s\n", text_onegin_str[i]);
    //     i = i + 1;
    //     // printf( "i = %ld\n", i);
    // }
    qsort(massive_ptr_of_struct, num_of_str, sizeof(char*), compare_str);
    for (i=0; i < num_of_str; )
    {
        fputs(&(massive_ptr_of_struct->text_onegin_str[i]), out_file);
        fputs("\n", out_file);
        i = i + 1;
        // printf( "i = %ld\n", i);
    }
    free(massive_buffer);
    free(massive_ptr_of_struct);
}

/*********************************************************************************************************************************************************/

int compare_str(const void *a, const void *b) 
{
    const char *str_a = (const char *)a;
    const char *str_b = (const char *)b;

    // printf("---------\n");
    // printf("1> %s\n", *str_a);
    // printf("2> %s\n", *str_b);
    int res = strcmp_for_onegin(str_a, str_b);
    // printf("res = %d\n", res);
    
    
    return res;
}

/*********************************************************************************************************************************************************/

int strcmp_for_onegin(const char *s1, const char *s2)
{
    while (isspace(*s1) != 0 || ispunct(*s1) != 0)
    {
        s1++;
    }
    while (isspace(*s2) != 0 || ispunct(*s2) != 0)
    {
        s2++;
    }
    while (*s1 && (*s1 == *s2))
    {
        s1++;
        s2++;
    }

    return *s1 - *s2;
}