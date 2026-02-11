#include "Ls.h"

static int name_cmp(const char *a, const char *b)
{
    while (*a && *b)
    {
        char ca = ft_tolower(*a);
        char cb = ft_tolower(*b);

        if (ca != cb)
            return (unsigned char)ca - (unsigned char)cb;

        a++;
        b++;
    }

    if (*a || *b)
        return (unsigned char)ft_tolower(*a)
             - (unsigned char)ft_tolower(*b);
    return ft_strcmp(a, b);
}


int file_cmp(t_file *a, t_file *b, t_env *env)
{
    int r;
    if (env->flags & OPT_T)
    {
        if (a->st.st_mtime != b->st.st_mtime)
            r = (a->st.st_mtime > b->st.st_mtime) ? -1 : 1;
        else
            r = name_cmp(a->name, b->name);
    }
    else
        r = name_cmp(a->name, b->name);
    if (env->flags & OPT_RR)
        r = -r;
    return r;
}

void sort_files(t_file **head, t_env *env)
{
    t_file *i;
    t_file *j;
    char *tmp_name;
    char *tmp_path;
    struct stat tmp_st;

    for (i = *head; i; i = i->next)
    {
        for (j = i->next; j; j = j->next)
        {
            if (file_cmp(i, j, env) > 0)
            {
                tmp_name = i->name;
                tmp_path = i->path;
                tmp_st = i->st;

                i->name = j->name;
                i->path = j->path;
                i->st = j->st;

                j->name = tmp_name;
                j->path = tmp_path;
                j->st = tmp_st;
            }
        }
    }
}
