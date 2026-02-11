#include "Ls.h"

void safe_write(const char *s)
{
    if (!s)
        return;
    write(1, s, ft_strlen(s));
}

char *path_join(const char *a, const char *b)
{
    size_t la = ft_strlen(a);
    size_t lb = ft_strlen(b);
    char *r = malloc(la + lb + 2);
    if (!r)
        exit(1);
    ft_memcpy(r, a, la);
    if (la && a[la - 1] != '/')
        r[la++] = '/';
    ft_memcpy(r + la, b, lb);
    r[la + lb] = '\0';
    return r;
}

void process_path(char *path, t_env *env, int print_name)
{
    struct stat st;
    if (lstat(path, &st) == -1)
    {
        perror(path);
        env->error = 1;
        return;
    }
    if (S_ISDIR(st.st_mode))
    {
        if (print_name)
        {
            safe_write(path);
            safe_write(":\n");
        }
        list_directory(path, env);
    }
    else
    {
        t_file f;
        f.name = path;
        f.path = path;
        f.st = st;
        f.next = NULL;
        print_files(&f, env);
    }
}

void parse_options(int argc, char **argv, t_env *env, int *first_path)
{
    int i = 1;
    env->flags = 0;
    while (i < argc && argv[i][0] == '-' && argv[i][1])
    {
        int j = 1;
        while (argv[i][j])
        {
            if (argv[i][j] == 'l') env->flags |= OPT_L;
            else if (argv[i][j] == 'R') env->flags |= OPT_R;
            else if (argv[i][j] == 'a') env->flags |= OPT_A;
            else if (argv[i][j] == 'r') env->flags |= OPT_RR;
            else if (argv[i][j] == 't') env->flags |= OPT_T;
            else
            {
                safe_write("ft_ls: illegal option -- ");
                write(1, &argv[i][j], 1);
                safe_write("\n");
                exit(1);
            }
            j++;
        }
        i++;
    }
    *first_path = i;
}

int main(int argc, char **argv)
{
    t_env env;
    int first;
    int i;
    int multiple;

    env.error = 0;
    parse_options(argc, argv, &env, &first);
    if (first >= argc)
    {
        process_path(".", &env, 0);
        return env.error;
    }
    multiple = (argc - first > 1);
    i = first;
    while (i < argc)
    {
        if (multiple)
        {
            safe_write(argv[i]);
            safe_write(":\n");
        }
        process_path(argv[i], &env, 0);
        if (++i < argc)
            safe_write("\n");
    }
    return env.error;
}
