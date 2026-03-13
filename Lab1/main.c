#include <stdio.h>
#include <stdlib.h>

// 定義 Linked-list 的 Node 結構 (不需要 count 了)
struct Node {
    char c;
    struct Node* next;
};

int main() {
    struct Node* head = NULL;
    struct Node* tail = NULL;
    struct Node* current = NULL;

    // 讀取自己本身的程式碼檔案
    FILE *file = fopen(__FILE__, "r");
    if (file == NULL) {
        printf("無法開啟檔案\n");
        return 1;
    }

    int ch;
    // 逐字元讀取，"依序" 全部串進 Linked-list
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

    // ==========================================
    // 嚴格規定：從 link-list 把每一個 char 輸出
    // 格式依照簡報要求：前後加上單引號，以空白隔開
    // ==========================================
    current = head;
    while (current != NULL) {
        if (current->c == '\n') {
            printf("'\\n' ");   // 換行字元印成 '\n'
        } else if (current->c == '\t') {
            printf("'\\t' ");   // tab 印成 '\t'
        } else if (current->c == '\r') {
            printf("'\\r' ");   
        } else if (current->c == ' ') {
            printf("' ' ");     // 空白字元印成 ' ' (也可以改印簡報上的底線符號)
        } else {
            // 其他一般字元直接印出
            printf("'%c' ", current->c);
        }
        
        // 印出後順便釋放記憶體，並往下一個節點前進
        struct Node* temp = current;
        current = current->next;
        free(temp);
    }
    
    printf("\n"); // 最後補個換行讓版面乾淨

    return 0;
}
