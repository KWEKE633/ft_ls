#ifndef LS_H
#define LS_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <errno.h>
#include <string.h>

#define OPT_L 1
#define OPT_R 2
#define OPT_A 4
#define OPT_RR 8
#define OPT_T 16

typedef struct s_file
{
    char            *name;
    char            *path;
    struct stat     st;
    struct s_file   *next;
}   t_file;

typedef struct s_env
{
    int flags;
    int error;
}   t_env;

typedef struct s_pad
{
    int link_w;
    int size_w;
    int user_w;
    int group_w;
}   t_pad;

void    parse_options(int argc, char **argv, t_env *env, int *first_path);
void    process_path(char *path, t_env *env, int print_name);
void    list_directory(char *path, t_env *env);
void    print_files(t_file *files, t_env *env);
void    print_number(long n);

void    free_files(t_file *files);
int     file_cmp(t_file *a, t_file *b, t_env *env);
void    sort_files(t_file **head, t_env *env);
void    safe_write(const char *s);
char    *path_join(const char *a, const char *b);

void push_file(t_file **head, t_file *f);
t_file *new_file(const char *name, const char *path);

// utils
size_t	ft_strlen(const char *s);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char *ft_strdup(const char *s);
int	ft_strcmp(const char *s1, const char *s2);
char ft_tolower(char c);

#endif
