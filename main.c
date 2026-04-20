

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "nodes.h"
#include "functions.h"

#define lowerbound 8
#define upperbound 15
#define numchar 30
int main()
{
    FILE *csv_file = fopen("user_details.csv", "r");
    if (csv_file == NULL)
    {
        perror("Error opening the CSV file");
        return 1;
    }
    // Parse CSV data and create users
    user_t *users = read_CSV_and_create_users(csv_file, 50);

    fclose(csv_file);
    
    char option = '0';
    char input[10];
    char username[numchar];
    char password[numchar];
    char n_password[numchar];
    user_t *curr_user = NULL;

    while (option != '6') {
        print_menu();
        scanf("%s", input);
        
        option = input[0];

        if (strlen(input) > 1) {
            option = '0'; 
        }

        switch(option) {
            case '1':
                printf("\nEnter a username: ");
                scanf("%s", username);
                curr_user = find_user(users, username);
                if (curr_user != NULL) {
                    printf("\nUser already exists.\n");
                }
                else {
                    printf("Enter an up to 15 characters password: ");
                    scanf("%s", password);
                    while (strlen(password) < lowerbound || strlen(password) >= upperbound) {
                        printf("Password must be at least 8 characters and max 15. Try again: ");
                        scanf("%s", password);
                    }
                    users = add_user(users, username, password);
                    printf("\n**** User Added! ****\n");
                }
                break;
                
            case '2':
                printf("\nEnter username to update their password: ");
                scanf("%s", username);
                curr_user = find_user(users, username);
                if (curr_user == NULL) {
                    printf("\n------------------------------------------------\n");
                    printf("                  User not found.                \n");
                    printf("------------------------------------------------\n");
                }
                else {
                    printf("Enter password: ");
                    scanf("%s", password);
                    if (strcmp(curr_user->password, password) == 0) {
                        printf("Enter a new password, up to 15 characters: ");
                        scanf("%s", n_password);
                        while (strlen(n_password) < lowerbound || strlen(n_password) >= upperbound) {
                            printf("Password must be at least 8 characters and max 15. Try again: ");
                            scanf("%s", n_password);
                        }
                        strcpy(curr_user->password, n_password);
                        printf("\n**** Password changed! ****\n");
                    }
                    else {
                        printf("\nError: Password incorrect.\n");
                    }
                }
                break;

            case '3':
                printf("\nEnter username to manage their posts: ");
                scanf("%s", username);
                curr_user = find_user(users, username);
                if (curr_user == NULL) {
                    printf("\n------------------------------------------------\n");
                    printf("                  User not found.                \n");
                    printf("------------------------------------------------\n");
                }
                else {
                    char post_option = '0';
                    char post_input[numchar];
                    while (post_option != '3') {
                        printf("\n------------------------------------------------\n");
                        printf("             Managing %s's posts             \n", curr_user->username);
                        printf("------------------------------------------------\n");
                        printf("             %s's posts             \n", curr_user->username);
                        display_all_user_posts(curr_user);
                        printf("------------------------------------------------\n");
                        printf("1. Add a new post\n");
                        printf("2. Remove a post\n");
                        printf("3. Return to main menu\n");
                        printf("Enter your choice: ");

                        scanf("%s", post_input);
                        post_option = post_input[0];
                        if (strlen(post_input) > 1) { 
                            post_option = '0'; 
                        }

                        switch(post_option) {
                            case '1': {
                                char post_content[250];
                                printf("Enter your post content: ");
                                scanf(" %[^\n]s", post_content);
                                add_post(curr_user, post_content);
                                break;
                            }
                            case '2':
                                if (delete_post(curr_user)) {
                                    printf("\nPost deleted successfully.\n");
                                } else {
                                    printf("\nNo posts to delete.\n");
                                }
                                break;
                            case '3':
                                break;
                            default:
                                printf("\nInvalid option. Please try again.\n");
                                break;
                        }
                    }
                }
                break;

            case '4':
                printf("\nEnter a username to manage their friends: ");
                scanf("%s", username);
                curr_user = find_user(users, username);
                if (curr_user == NULL) {
                    printf("\n------------------------------------------------\n");
                    printf("                  User not found.                \n");
                    printf("------------------------------------------------\n");
                } 
                else {
                    char friend_option = '0';
                    char friend_input[20];
                    while (friend_option != '3') {
                        printf("\n------------------------------------------------\n");
                        printf("             Managing %s's friends             \n", curr_user->username);
                        printf("------------------------------------------------\n");
                        printf("1. Add a new friend\n");
                        printf("2. Remove a friend\n");
                        printf("3. Return to main menu\n");
                        printf("Enter your choice: ");

                        scanf("%s", friend_input);
                        friend_option = friend_input[0];
                        if (strlen(friend_input) > 1) {
                            friend_option = '0';
                        }

                        switch(friend_option) {
                            case '1': {
                                char friend_name[numchar];
                                printf("Enter a new friend's name: ");
                                scanf("%s", friend_name);
                                add_friend(curr_user, friend_name);
                                printf("\nFriend added to the list.\n");
                                break;
                            }
                            case '2':
                                display_user_friends(curr_user);
                                if (curr_user->friends != NULL) {
                                    char friend_name[30];
                                    printf("Enter a friend's name to delete: ");
                                    scanf("%s", friend_name);
                                    if (delete_friend(curr_user, friend_name)) {
                                        printf("\nUpdated list of %s's friends:\n", curr_user->username);
                                        display_user_friends(curr_user);
                                    } else {
                                        printf("\nInvalid friend's name\n");
                                    }
                                }
                                break;
                            case '3':
                                break;
                            default:
                                printf("\nInvalid option. Please try again.\n");
                                break;
                        }
                    }
                }
                break;

            case '5':
                printf("\nEnter a username to display their posts: ");
                scanf("%s", username);
                curr_user = find_user(users, username);
                if (curr_user == NULL) {
                    printf("\n------------------------------------------------\n");
                    printf("                  User not found.                \n");
                    printf("------------------------------------------------\n");
                } else {
                    display_posts_by_n(curr_user, 3);
                }
                break;

            case '6':
                printf("\nThank you for using facebook!\n");
                teardown(users);
                break;

            default:
                printf("\nInvalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}