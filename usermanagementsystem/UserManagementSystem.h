#ifndef USERMANAGEMENTSYSTEM_H
#define USERMANAGEMENTSYSTEM_H
#include <stdio.h>
#include <string.h>
#define mgroups 4
typedef enum{
    group_unassigned = -1,
    root_user = 0,
    system_users = 201,
    operator_users = 1001,
    observer_users = 2001
} groups;
typedef struct user{
    char name[50];
    int age;
    char id[20];
    groups groups[mgroups];
    struct user* next;
} user;
user* init();
int count_users(user* root);
void print_user(user* root, char* id);
void create_user(user* root, char* name, int age, char* id, groups groups[]);
void modify_user(user* root, char* id, char* new_name, int new_age, groups new_groups[]);
void delete_user(user* root, char* id);
void add_group(user* root, char* id, groups group);
void print_system(user* root);
void export_system(user* root);
void delete_all_users(user* root);
#endif
