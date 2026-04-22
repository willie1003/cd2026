#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


struct Node {
    char c;
    struct Node* next;
};


void checkKeywordOrID(char* str) {
    if (strcmp(str, "int") == 0) printf("%s: TYPE_TOKEN\n", str);
    else if (strcmp(str, "main") == 0) printf("%s: MAIN_TOKEN\n", str);
    else if (strcmp(str, "if") == 0) printf("%s: IF_TOKEN\n", str);
    else if (strcmp(str, "else") == 0) printf("%s: ELSE_TOKEN\n", str);
    else if (strcmp(str, "while") == 0) printf("%s: WHILE_TOKEN\n", str);
    else if (strcmp(str, "return") == 0) printf("%s: RETURN_TOKEN\n", str);
    else printf("%s: ID_TOKEN\n", str);
}

int main() {
    struct Node* head = NULL;
    struct Node* tail = NULL;
    struct Node* current = NULL;

    
    FILE *file = fopen(__FILE__, "r");
    if (file == NULL) {
        printf("??????\n");
        return 1;
    }

    
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->c = (char)ch;
        newNode->next = NULL;

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(file);

    
    current = head;
    char buffer[256];
    int bufIdx = 0;

    while (current != NULL) {
        char c = current->c;

        
        if (isspace(c)) {
            struct Node* temp = current;
            current = current->next;
            free(temp); 
            continue;
        }

        
        if (isalpha(c) || c == '_') {
            bufIdx = 0;
            while (current != NULL && (isalnum(current->c) || current->c == '_')) {
                buffer[bufIdx++] = current->c;
                struct Node* temp = current;
                current = current->next;
                free(temp);
            }
            buffer[bufIdx] = '\0';
            checkKeywordOrID(buffer);
            continue;
        }

        
        if (isdigit(c)) {
            bufIdx = 0;
            while (current != NULL && isdigit(current->c)) {
                buffer[bufIdx++] = current->c;
                struct Node* temp = current;
                current = current->next;
                free(temp);
            }
            buffer[bufIdx] = '\0';
            printf("%s: INT_LITERAL\n", buffer);
            continue;
        }

        
        if (c == '=') {
            if (current->next != NULL && current->next->c == '=') {
                printf("==: EQUAL_TOKEN\n");
                struct Node* temp1 = current;
                struct Node* temp2 = current->next;
                current = current->next->next;
                free(temp1); free(temp2);
            } else {
                printf("=: ASSIGN_TOKEN\n");
                struct Node* temp = current;
                current = current->next;
                free(temp);
            }
            continue;
        }
        
        if (c == '>') {
            if (current->next != NULL && current->next->c == '=') {
                printf(">=: GREATEREQUAL_TOKEN\n");
                struct Node* temp1 = current;
                struct Node* temp2 = current->next;
                current = current->next->next;
                free(temp1); free(temp2);
            } else {
                printf(">: GREATER_TOKEN\n");
                struct Node* temp = current;
                current = current->next;
                free(temp);
            }
            continue;
        }

       
        if (c == '+') printf("+: PLUS_TOKEN\n");
        else if (c == '-') printf("-: MINUS_TOKEN\n");
        else if (c == '*') printf("*: MULTIPLY_TOKEN\n");
        else if (c == '/') printf("/: DIVIDE_TOKEN\n");
        else if (c == '(') printf("(: LEFTPAREN_TOKEN\n");
        else if (c == ')') printf("): RIGHTPAREN_TOKEN\n");
        else if (c == '{') printf("{: LEFTBRACE_TOKEN\n");
        else if (c == '}') printf("}: RIGHTBRACE_TOKEN\n");
        else if (c == ';') printf(";: SEMICOLON_TOKEN\n");
        else printf("%c: UNKNOWN_TOKEN\n", c);

        struct Node* temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}
