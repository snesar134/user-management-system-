#include "UserManagementSystem.h"
#include <stdio.h>


int main() {
    user* rootUser = init();
    int choice;

    do {
        printf("\nMenu:\n");
        printf("1. Count users\n");
        printf("2. Print a user\n");
        printf("3. Create a user\n");
        printf("4. Modify a user\n");
        printf("5. Delete a user\n");
        printf("6. Add a group to a user\n");
        printf("7. Print the system\n");
        printf("8. Export the system\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Total users: %d\n", count_users(rootUser));
                break;
            }
            case 2: {
                char id[20];
                printf("Enter user ID: ");
                scanf("%s", id);
                print_user(rootUser, id);
                break;
            }
            case 3: {
                char name[50], id[20];
                int age;
                groups groups[mgroups] = {group_unassigned, group_unassigned, group_unassigned, group_unassigned};
                printf("Enter name, age, ID, and up to 4 groups (-1 for unassigned): ");
                scanf("%s %d %s", name, &age, id);
                for (int i = 0; i < mgroups; i++) {
                    scanf("%d", (int*)&groups[i]);
                }
                create_user(rootUser, name, age, id, groups);
                break;
            }

            case 4: {
                char id[20], new_name[50];
                int new_age;
                groups new_groups[mgroups] = {group_unassigned, group_unassigned, group_unassigned, group_unassigned};
                printf("Enter ID, new name, new age, and up to 4 new groups (-1 for unassigned): ");
                scanf("%s %s %d", id, new_name, &new_age);
                for (int i = 0; i < mgroups; i++) {
                    scanf("%d", (int*)&new_groups[i]);
                }
                modify_user(rootUser, id, new_name, new_age, new_groups);
                break;
            }
            case 5: {
                char id[20];
                printf("Enter user ID: ");
                scanf("%s", id);
                delete_user(rootUser, id);
                break;
            }
            case 6: {
                char id[20];
                groups group;
                printf("Enter user ID and group to add: ");
                scanf("%s %d", id, (int*)&group);
                add_group(rootUser, id, group);
                break;
            }
            case 7: {
                print_system(rootUser);
                break;
            }
            case 8: {
                export_system(rootUser);
                break;
            }
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    delete_all_users(rootUser);

    return 0;
}
