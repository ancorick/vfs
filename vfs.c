#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Folder
{
    char name[50];
    struct Folder *parent;
    struct Folder *children[100];
    int count;
};

struct Folder *current;

struct Folder *createFolder(char name[], struct Folder *parent)
{
    struct Folder *folder = malloc(sizeof(struct Folder));

    strcpy(folder->name, name);
    folder->parent = parent;
    folder->count = 0;
    return folder;
}

void freeFolder(struct Folder *folder)
{
    for (int i = 0; i < folder->count; i++)
    {
        freeFolder(folder->children[i]);
    }
    free(folder);
}

int find(char name[])
{
    for (int i = 0; i < current->count; i++)
    {
        if (strcmp(current->children[i]->name, name) == 0)
        {
            return i;
        }
    }
    return -1;
}

int isBadName(char name[])
{
    return strcmp(name, ".") == 0 || strcmp(name, "..") == 0 || strchr(name, '/') != NULL || find(name) != -1;
}

void printPath(struct Folder *folder)
{
    if (folder->parent != NULL)
    {
        printPath(folder->parent);
    }
    printf("%s/", folder->name);
}

void ls(void)
{
    for (int i = 0; i < current->count; i++)
    {
        printf("%s\n", current->children[i]->name);
    }
}

void makeFolder(char name[])
{
    if (isBadName(name) || current->count == 100)
    {
        printf("Error: can't create this folder\n");
        return;
    }

    current->children[current->count] = createFolder(name, current);
    current->count++;
}

void removeFolder(char name[])
{
    int i = find(name);

    if (i == -1)
    {
        printf("Error: folder not found\n");
        return;
    }

    freeFolder(current->children[i]);
    current->count--;
    current->children[i] = current->children[current->count];
}

void renameFolder(char oldName[], char newName[])
{
    int i = find(oldName);

    if (i == -1 || isBadName(newName))
    {
        printf("Error: can't rename this folder\n");
        return;
    }

    strcpy(current->children[i]->name, newName);
}

void cd(char name[], struct Folder *root)
{
    int i = find(name);

    if (strcmp(name, "/") == 0)
    {
        current = root;
    }
    else if (strcmp(name, "..") == 0)
    {
        if (current != root)
        {
            current = current->parent;
        }
    }
    else if (i != -1)
    {
        current = current->children[i];
    }
    else
    {
        printf("Error: folder not found\n");
    }
}

int main(void)
{
    char command[50] = "";
    char a[50] = "";
    char b[50] = "";

    struct Folder *root = createFolder("", NULL);
    current = root;

    while (strcmp(command, "exit") != 0)
    {
        printPath(current);
        printf("> ");

        if (scanf("%49s", command) != 1)
        {
            break;
        }

        if (strcmp(command, "pwd") == 0)
        {
            printPath(current);
            printf("\n");
        }
        else if (strcmp(command, "ls") == 0)
        {
            ls();
        }
        else if (strcmp(command, "mkdir") == 0)
        {
            scanf("%49s", a);
            makeFolder(a);
        }
        else if (strcmp(command, "cd") == 0)
        {
            scanf("%49s", a);
            cd(a, root);
        }
        else if (strcmp(command, "rmdir") == 0)
        {
            scanf("%49s", a);
            removeFolder(a);
        }
        else if (strcmp(command, "rename") == 0)
        {
            scanf("%49s %49s", a, b);
            renameFolder(a, b);
        }
        else if (strcmp(command, "exit") != 0)
        {
            printf("Error: unknown command\n");
        }
    }

    freeFolder(root);
    return 0;
}
