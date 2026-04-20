
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>
#include <ctype.h>
#include "a3_nodes.h"
#include "a3_functions.h"


void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

user_t *add_user(user_t *users, const char *username, const char *password) {
    user_t *n_user = malloc(sizeof(user_t));
    
    // Check if memory allocation was successful
    if (n_user == NULL) {
        printf("Memory allocation failed for new user.\n");
        return users; 
    }

    strcpy(n_user->username, username);
    to_lowercase(n_user->username);
    strcpy(n_user->password, password);
    n_user->friends = NULL;
    n_user->posts = NULL;
    n_user->next = NULL;

    if (users == NULL || strcmp(n_user->username, users->username) < 0) {
        n_user->next = users;
        return n_user;
    }

    user_t *curr = users;
    while (curr->next != NULL && strcmp(curr->next->username, n_user->username) < 0) {
        curr = curr->next;
    }

    n_user->next = curr->next;
    curr->next = n_user;

    return users;
}

user_t *find_user(user_t *users, const char *username) {
    char lower_user[30];
    strcpy(lower_user, username);
    to_lowercase(lower_user);
    user_t *curr = users;
    while (curr != NULL) {
        if (strcmp(curr->username, lower_user) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

friend_t *create_friend(const char *username) {
    friend_t *n_friend = malloc(sizeof(friend_t));

    if (n_friend == NULL) {
        printf("Memory allocation failed for new friend.\n");
        return NULL;
    }

    strcpy(n_friend->username, username);
    to_lowercase(n_friend->username);
    n_friend->next = NULL;
    return n_friend;
}

void add_friend(user_t *user, const char *friend) {
    friend_t *n_friend = create_friend(friend);

    if (n_friend == NULL) {
        return;
    }

    if (user->friends == NULL || strcmp(n_friend->username, user->friends->username) < 0) {
        n_friend->next = user->friends;
        user->friends = n_friend;
        return;
    }

    friend_t *curr = user->friends;
    while (curr->next != NULL && strcmp(curr->next->username, n_friend->username) < 0) {
        curr = curr->next;
    }

    n_friend->next = curr->next;
    curr->next = n_friend;
}

_Bool delete_friend(user_t *user, char *friend_name) {
    char lower_friend[30];
    strcpy(lower_friend, friend_name);
    to_lowercase(lower_friend);

    if (user->friends == NULL) {
        return false;
    }

    if (strcmp(user->friends->username, lower_friend) == 0) {
        friend_t *temp = user->friends;
        user->friends = user->friends->next;
        free(temp);
        return true;
    }

    friend_t *curr = user->friends;
    while (curr->next != NULL && strcmp(curr->next->username, lower_friend) != 0) {
        curr = curr->next;
    }

    if (curr->next != NULL) {
        friend_t *temp = curr->next;
        curr->next = curr->next->next;
        free(temp);
        return true;
    }

    return false;
}

post_t *create_post(const char *text) {
    post_t *n_post = malloc(sizeof(post_t));
    if (n_post == NULL) {
        printf("Memory allocation failed for new post.\n");
        return NULL;
    }

    strcpy(n_post->content, text);
    n_post->next = NULL;
    return n_post;
}

void add_post(user_t *user, const char *text) {
    post_t *n_post = create_post(text);
    if (n_post == NULL) {
        return;
    }

    n_post->next = user->posts;
    user->posts = n_post;
}

_Bool delete_post(user_t *user) {
    if (user->posts == NULL) {
        return false;
    }
    
    post_t *temp = user->posts;
    user->posts = user->posts->next;
    free(temp);
    return true;
}

void display_all_user_posts(user_t *user) {
    if (user->posts == NULL) {
        printf("No posts available for %s\n", user->username);
        return;
    }
    
    post_t *curr = user->posts;
    int count = 1;
    while (curr != NULL) {
        printf("%d - %s\n", count, curr->content);
        curr = curr->next;
        count++;
    }
}

void display_user_friends(user_t *user) {
    if (user->friends == NULL) {
        printf("No friends available for %s\n", user->username);
        return;
    }

    friend_t *curr = user->friends;
    int count = 1;
    while (curr != NULL) {
        printf("%d- %s\n", count, curr->username);
        curr = curr->next;
        count++;
    }
}

void display_posts_by_n(user_t *user, int number) {
    if (user->posts == NULL) {
        printf("No posts available for %s\n", user->username);
        return;
    }

    post_t *curr = user->posts;
    int count = 0;
    char choice;

    while (curr != NULL) {
        printf("%d - %s\n", count + 1, curr->content);
        curr = curr->next;
        count++;

        if (count % number == 0 && curr != NULL) {
            printf("Do you want to display more posts? (Y/N): ");
            scanf(" %c", &choice);
            if (choice == 'n' || choice == 'N') {
                return;
            }
        }
    }
    printf("All posts have been displayed.\n");
}

void teardown(user_t *users) {
    user_t *curr_user = users;
    while (curr_user != NULL) {
        friend_t *curr_friend = curr_user->friends;
        while (curr_friend != NULL) {
            friend_t *temp_f = curr_friend;
            curr_friend = curr_friend->next;
            free(temp_f);
        }

        post_t *curr_post = curr_user->posts;
        while (curr_post != NULL) {
            post_t *temp_p = curr_post;
            curr_post = curr_post->next;
            free(temp_p);
        }

        user_t *temp_u = curr_user;
        curr_user = curr_user->next;
        free(temp_u);
    }
}

void print_menu() {
    printf("\n*********************************************\n");
    printf("                  MAIN MENU:                 \n");
    printf("*********************************************\n");
    printf("1. Register a new user\n");
    printf("2. Manage a user's profile (change password)\n");
    printf("3. Manage a user's posts (add/remove)\n");
    printf("4. Manage a user's friends (add/remove)\n");
    printf("5. Display a user's posts\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}



/*
   ******** DONT MODIFY THIS FUNCTION ********
   Function that reads users from the text file.
   IMPORTANT: This function shouldn't be modified and should be used as is
   ******** DONT MODIFY THIS FUNCTION ********
*/
user_t *read_CSV_and_create_users(FILE *file, int num_users)
{
    srand(time(NULL));
    user_t *users = NULL;
    char buffer[500];
    fgets(buffer, sizeof(buffer), file); // Read and discard the header line
    int count = 0;
    for (int i = 0; i < num_users; i++)
    {
        fgets(buffer, sizeof(buffer), file);
        buffer[strcspn(buffer, "\r\n")] = 0; // Remove newline characters

        char *token = strtok(buffer, ",");
        char *token2 = strtok(NULL, ",");
        users = add_user(users, token, token2);
        char *username = token;

        token = strtok(NULL, ",");

        user_t *current_user = users;
        for (; current_user != NULL && strcmp(current_user->username, username) != 0; current_user = current_user->next)
            ;

        while (token != NULL && strcmp(token, ",") != 0 && count < 3)
        {
            if (strcmp(token, " ") != 0)
            {
                add_friend(current_user, token);
            }
            token = strtok(NULL, ",");
            count++;
        }
        count = 0;

        // token = strtok(NULL, ",");
        while (token != NULL && strcmp(token, ",") != 0)
        {
            add_post(current_user, token);
            token = strtok(NULL, ",");
        }
    }
    return users;
}
