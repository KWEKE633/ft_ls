#include "Ls.h"

t_file *new_file(const char *name, const char *path)
{
    t_file *f = malloc(sizeof(t_file));
    if (!f)
        exit(1);
    f->name = ft_strdup(name);
    f->path = ft_strdup(path);
    if (lstat(path, &f->st) == -1)
        perror(name);
    f->next = NULL;
    return f;
}

void push_file(t_file **head, t_file *f)
{
    f->next = *head;
    *head = f;
}

void free_files(t_file *files)
{
    t_file *tmp;
    while (files)
    {
        tmp = files->next;
        free(files->name);
        free(files->path);
        free(files);
        files = tmp;
    }
}
