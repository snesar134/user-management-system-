#include <stdio.h>
#include "UserManagementSystem.h"
#include <stdlib.h>
#include <string.h>
user* init()
{
    user* r_user = (user*) malloc (sizeof(user));
    strcpy (r_user->name, "root");
    r_user->age = 33;
    strcpy (r_user->id, "0");
    r_user->groups[0] = root_user;
    r_user->groups[1] = system_users;
    r_user->groups[2] = operator_users;
    r_user->groups[3] = observer_users;
    r_user->next = NULL;
    return r_user;
}
int count_users(user* root){
    int cnt = 0;
    user* current = root;
    while (current){
        ++cnt;
        current = current->next;
    }
    return cnt;
}
char* get_group_name(groups group) {
    if (group == root_user) {
        return "root_user";
    } else if (group == system_users) {
        return "system_users";
    } else if (group == operator_users) {
        return "operator_users";
    } else if (group == observer_users) {
        return "observer_users";
    } else {
        return "group_unassigned";
    }
}
void print_user(user* root, char* id){
    printf("%s ", root->name);
    user* current = root;
    while(current){
        if(strcmp(current->id, id)== 0){
            printf("name - %s\nage - %d\nid - %s\ngroups - [ ", current->name, current->age, current->id);
            for(int i = 0; i < mgroups; i++){
                if(current->groups[i] != group_unassigned){
                    printf("%s ", get_group_name(current->groups[i]));
                }
            }
            printf("]\n");
            return;
        }
        current = current->next;
    }
    printf("user with id %s not found\n", id);
}
void create_user(user* root, char* name, int age, char* id, groups group[]){
    user* new_user = (user*)malloc(sizeof(user));
    new_user->age = age;
    strncpy(new_user->name, name, sizeof(new_user->name)- 1);
    new_user->name[sizeof(new_user->name)- 1] = '\0';
    strncpy(new_user->id, id, sizeof(new_user->id)- 1);
    new_user->id[sizeof(new_user->id)- 1] = '\0';
    for(int i = 0; i < mgroups; i++){
        if (group[i] == -1) {
            new_user->groups[i] = group_unassigned;
        }
        else{
            new_user->groups[i] = group[i];
        }
    }
    new_user->next = NULL;
    user* current = root;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = new_user;
}
void modify_user(user* root, char* id, char* new_name, int new_age, groups new_groups[]){
    user* current = root;
    while(current){
        if (strcmp(current->id, id)== 0){
            strcpy(current->name, new_name);
            current->age = new_age;
            for (int i = 0; i < mgroups; i++){
                current->groups[i] = new_groups[i];
            }
            return;
        }
        current = current->next;
    }
    printf("user with id %s not found\n", id);
}
void delete_user(user* root, char* id){
    user* current = root;
    user* previous = NULL;
    while(current){
        if(strcmp(current->id, id)== 0){
            if(previous){
                previous->next = current->next;
            }
            else{
                root = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}
void add_group(user* root, char* id, groups group){
    user* current = root;
    while(current){
        if(strcmp(current->id, id)== 0){
            for(int i = 0; i < mgroups; i++){
                if(current->groups[i] == group_unassigned){
                    current->groups[i] = group;
                    return;
                }
            }
        }
    }
}
void print_system(user* root){
    user* current = root;
    while(current){
        print_user(root, current->id);
        current=current->next;
    }
}
void export_system(user* root){
    FILE* fptr;
    fptr = fopen("output.txt", "w");
    fprintf(fptr, "user id   UserName      age  groups\n");
    user* current = root;
    while(current){
        fprintf(fptr,"%s %s %d [ ", current->id, current->name, current->age);
        for (int i = 0; i < mgroups; i++) {
            if (current->groups[i] != group_unassigned) {
                fprintf(fptr, "%s ", get_group_name(current->groups[i]));
            }
        }
        fprintf(fptr, "]\n");
        current = current->next;
    }
    fclose(fptr);
}
void delete_all_users(user* root){
    user* current = root;
    user* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}