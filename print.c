#include "Ls.h"

static void print_total(t_file *files)
{
    long total = 0;

    while (files)
    {
        total += files->st.st_blocks;
        files = files->next;
    }
    safe_write("total ");
    print_number(total / 2);
    safe_write("\n");
}

static int num_len(long n)
{
    int len = 1;

    while (n >= 10)
    {
        n /= 10;
        len++;
    }
    return len;
}

static int str_len(const char *s)
{
    int i = 0;

    while (s && s[i])
        i++;
    return i;
}

void compute_padding(t_file *files, t_pad *pad)
{
    struct passwd *pw;
    struct group  *gr;

    pad->link_w = 0;
    pad->size_w = 0;
    pad->user_w = 0;
    pad->group_w = 0;

    while (files)
    {
        pw = getpwuid(files->st.st_uid);
        gr = getgrgid(files->st.st_gid);

        if (num_len(files->st.st_nlink) > pad->link_w)
            pad->link_w = num_len(files->st.st_nlink);

        if (num_len(files->st.st_size) > pad->size_w)
            pad->size_w = num_len(files->st.st_size);

        if (str_len(pw ? pw->pw_name : "?") > pad->user_w)
            pad->user_w = str_len(pw ? pw->pw_name : "?");

        if (str_len(gr ? gr->gr_name : "?") > pad->group_w)
            pad->group_w = str_len(gr ? gr->gr_name : "?");

        files = files->next;
    }
}

void print_spaces(int n)
{
    while (n-- > 0)
        write(1, " ", 1);
}

void print_padded_number(long n, int width)
{
    int len = num_len(n);

    print_spaces(width - len);
    print_number(n);
}

void print_padded_str(const char *s, int width)
{
    int len = str_len(s);

    safe_write(s);
    print_spaces(width - len);
}

void print_mode(mode_t m)
{
    char s[11] = "----------";

    if (S_ISDIR(m)) s[0] = 'd';
    if (m & S_IRUSR) s[1] = 'r';
    if (m & S_IWUSR) s[2] = 'w';
    if (m & S_IXUSR) s[3] = 'x';
    if (m & S_IRGRP) s[4] = 'r';
    if (m & S_IWGRP) s[5] = 'w';
    if (m & S_IXGRP) s[6] = 'x';
    if (m & S_IROTH) s[7] = 'r';
    if (m & S_IWOTH) s[8] = 'w';
    if (m & S_IXOTH) s[9] = 'x';

    safe_write(s);
}

void print_time(time_t t)
{
    char *c = ctime(&t);

    if (!c)
        return;
    write(1, c + 4, 12);
}

void print_number(long n)
{
    char buf[32];
    int i = 30;

    buf[31] = '\0';

    if (n == 0)
        buf[i--] = '0';

    while (n > 0 && i >= 0)
    {
        buf[i--] = '0' + (n % 10);
        n /= 10;
    }
    safe_write(buf + i + 1);
}

void print_files(t_file *files, t_env *env)
{
    t_pad pad;
    struct passwd *pw;
    struct group  *gr;
    t_file *cur;

    if ((env->flags & OPT_L) && files)
    {
        compute_padding(files, &pad);
        print_total(files);
    }

    cur = files;
    while (cur)
    {
        if (env->flags & OPT_L)
        {
            pw = getpwuid(cur->st.st_uid);
            gr = getgrgid(cur->st.st_gid);

            print_mode(cur->st.st_mode);
            safe_write(" ");

            print_padded_number(cur->st.st_nlink, pad.link_w);
            safe_write(" ");

            print_padded_str(pw ? pw->pw_name : "?", pad.user_w);
            safe_write(" ");

            print_padded_str(gr ? gr->gr_name : "?", pad.group_w);
            safe_write(" ");

            print_padded_number(cur->st.st_size, pad.size_w);
            safe_write(" ");

            print_time(cur->st.st_mtime);
            safe_write(" ");

            safe_write(cur->name);

            if (S_ISLNK(cur->st.st_mode))
            {
                char buf[1024];
                ssize_t len;

                len = readlink(cur->path, buf, sizeof(buf) - 1);
                if (len > 0)
                {
                    buf[len] = '\0';
                    safe_write(" -> ");
                    safe_write(buf);
                }
            }

            safe_write("\n");
        }
        else
        {
            safe_write(cur->name);
            safe_write("\n");
        }
        cur = cur->next;
    }
}

