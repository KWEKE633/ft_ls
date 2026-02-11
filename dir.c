#include "Ls.h"

static int is_dot(const char *s)
{
    return (ft_strcmp(s, ".") == 0 || ft_strcmp(s, "..") == 0);
}

void list_directory(char *path, t_env *env)
{
    DIR *dir = opendir(path);
    struct dirent *ent;
    t_file *files = NULL;
    char *full;

    if (!dir)
    {
        perror(path);
        return;
    }
    while ((ent = readdir(dir)))
    {
        if (!(env->flags & OPT_A) && ent->d_name[0] == '.')
            continue;
        full = path_join(path, ent->d_name);
        push_file(&files, new_file(ent->d_name, full));
        free(full);
    }
    closedir(dir);
    sort_files(&files, env);
    print_files(files, env);

    if (env->flags & OPT_R)
    {
        t_file *f = files;
        while (f)
        {
            if (S_ISDIR(f->st.st_mode) && !is_dot(f->name))
            {
                safe_write("\n");
                safe_write(f->path);
                safe_write(":\n");
                list_directory(f->path, env);
            }
            f = f->next;
        }
    }
    free_files(files);
}
