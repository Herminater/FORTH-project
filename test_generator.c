
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "hashMapArray.h"
#include "stackArray.h"

#define MAX_STRING_LEN 1000
#define MAX_AMOUNT_OF_TOKENS 1000

// funktioner der laver tilfældige test-input
typedef struct node{
    char val[MAX_STRING_LEN];
    struct node * next;
    struct node * prior;
} node;

typedef struct token{
    char * name;
    int remove;
    int add;
} token;

typedef struct token_list{
    int count;
    token * list[MAX_AMOUNT_OF_TOKENS];
} token_list;

void insert_token(token_list * token_lst, char * name, int remove, int add){
    token * t = (token *) malloc(sizeof(token));
    t->name = name;
    t->remove = remove;
    t->add = add;

    token_lst->list[token_lst->count] = t;
    token_lst->count = token_lst->count + 1;

}


// fungerer ved at der er en token list. Altså en liste med funktioner og hvor meget de koster og giver
node * generate_test(int length){
    node * last = ( node *) malloc(sizeof(node));
    strcpy(last->val, "");
    last->prior = NULL;
    node * ref = last;
    node * ny;

    token_list * token_lst = (token_list *) malloc(sizeof(token_list));
    token_lst->count = 0;

    // typer af funktioner

    // insert_token(token_lst, "/", 2, 1);
    insert_token(token_lst, "*", 2, 1);
    insert_token(token_lst, "+", 2, 1);
    insert_token(token_lst, "-", 2, 1);
    // insert_token(token_lst, "%", 2, 1); doesn't exist in found correct implementation
    // insert_token(token_lst, "=", 2, 1);
    // insert_token(token_lst, ">", 2, 1);
    // insert_token(token_lst, "<", 2, 1);
    // insert_token(token_lst, "and", 2, 1);
    // insert_token(token_lst, "or", 2, 1);
    // insert_token(token_lst, "invert", 1, 1); skal skrives om:)
    insert_token(token_lst, ".", 1, 0);
    insert_token(token_lst, "emit", 1, 0);
    // insert_token(token_lst, "cr", 0, 0);
    insert_token(token_lst, "dup", 1, 2);
    insert_token(token_lst, "drop", 1, 0);
    insert_token(token_lst, "swap", 2, 2);
    insert_token(token_lst, "over", 2, 3);
    insert_token(token_lst, "rot", 3, 3);
  
    // get a random number
    srand(time(NULL));   // Initialization, should only be called once. / fra github
    int r = rand(); 
    int random_num;

    int curr_on_stack = 0;
    int curr_multiplier = 1;
    
    Stack * stk = init_stack(stk);


    // make i a number of functions
    for (int i = 0; i<length; i++){
        random_num = rand() % 3;
        ny = ( node *)  malloc(sizeof(node));

        if (random_num == 0){ // tal
            itoa(rand()%10, ny->val, 10); // hvad gør 10-tallet egentligt?
            curr_on_stack += 1;
        }

        else if (random_num == 1){
            token * ny_token = token_lst->list[rand() % (token_lst->count)];
            if (ny_token->remove > curr_on_stack || (((ny_token->remove) - (ny_token->add)) * (curr_multiplier)+1) > curr_on_stack){
                i--;
                free(ny);
                continue;
            }

            strcpy(ny->val, ny_token->name);
            curr_on_stack = curr_on_stack + (-ny_token->remove + ny_token->add) * curr_multiplier;
        }

        else if (random_num == 2){
            if (curr_on_stack >= 2*curr_multiplier){ // we need atleast 2 things on stack
                curr_on_stack -= 2;
                
                strcpy(ny->val, "do");
                curr_multiplier = curr_multiplier * (last->prior->val -  last->val);
                push(stk, last->prior->val-last->val);

            }
            else{
                i--;
                free(ny);
                continue;
            }
        }
        
        strcat(ny->val, " ");
        ny->next = NULL;    
        ny->prior = last;
        last->next = ny;
        last = ny;

    }

    int curr;
    while (!is_empty(stk)){
        curr = pop(stk);  
        ny = ( node *)  malloc(sizeof(node));
        strcpy(ny->val, "loop ");
        ny->next = NULL;    
        ny->prior = last;
        last->next = ny;
        last = ny; 

    }

    for (int i=0; i<curr_on_stack;i++){ // add alle . til inputtet
        ny = ( node *)  malloc(sizeof(node));
        strcpy(ny->val, ". ");
        ny->next = NULL;    
        ny->prior = last;
        last->next = ny;
        last = ny;
    }
    return ref;
}

char * ll_to_string(node * head){
    // lav plads på run-stack
    char * res = (char *)malloc(sizeof(char)*MAX_STRING_LEN);

    // tøm for garbage
    strcpy(res, "");
   
    while (head!=NULL){
        strcat(res, head->val);
        head = head->next;
    }

    return res;
}