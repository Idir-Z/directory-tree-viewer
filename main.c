#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdbool.h>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

void print_file(const char *name, bool is_dir, int indent)
{
    if (is_dir)
    {
        printf("%*s%s%s%", indent * 2, "", RED, name, RED);
    }
    else
    {
        printf("%*s%s%s%", indent * 2, "", GREEN, name, GREEN);
    }
    printf("\n");
    printf("%s%s", RESET, RESET);
}

int walk_path(const char *path, int indent)
{

    struct dirent *de;
    DIR *dir = opendir(path);

    if (dir == NULL)
    {
        fprintf(stderr, "failed to open directory");
        return 1;
    }

    while ((de = readdir(dir)) != NULL)
    {
        // ignore "." and ".."
        if (de->d_name[0] == '.')
        {
            continue;
        }
        char *name = de->d_name;
        struct stat info;
        size_t full_path_size = strlen(path) + strlen(name) + 2; // we add one for the '\' separator and another for the null terminator
        char fullPath[full_path_size];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", path, name);

        // printf("\nfull path is:%s\n", fullPath);
        stat(fullPath, &info);
        if (S_ISDIR(info.st_mode))
        {
            // IS DIRECTORY
            print_file(de->d_name, true, indent + 1);
            walk_path(fullPath, indent + 1);
            continue;
        }
        else
        {
            // IS FILE
            print_file(de->d_name, false, indent);
        }
        // if (indent)
        //     printf("\t");
        // printf("%s\n", de->d_name);
    }
    closedir(dir);

    return 0;
}

int main(int argc, char **argv)
{
    const char *path = "."; // default path is current

    if (argc > 1)
    {
        path = argv[1];
    }

    int err = walk_path(path, 0);

    return err;
}