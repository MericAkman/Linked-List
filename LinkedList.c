#include <stdio.h>
#include <stdlib.h>

struct listNode{
    int val;
    struct listNode* next;
};

struct listNode* Constructor(int val){
    struct listNode* node=(struct listNode*)malloc(sizeof(struct listNode));
    node->val=val;
    node->next=NULL;
    return node;
};

struct listNode* head=NULL;
struct listNode* tail=NULL;

void addNode(int value){
    struct listNode* node = Constructor(value);
    if(head==NULL){
            head=node; tail=node;
    } else{
        tail->next=node; tail=node;
    }
}

struct listNode* deleteDublicates(struct listNode* head){
    if(head==NULL) return NULL;

    struct listNode* curr = head;

    while(curr && curr->next){
        struct listNode* temp = curr;
        while(temp->next){
            if(curr->val == temp->next->val){
                struct listNode* deletedNode = temp->next;
                temp->next = deletedNode->next;
                free(deletedNode);
            }
            else{
                temp=temp->next;
            }
        }
        curr = curr->next;
    }
    return head;
};

struct listNode* sortList(struct listNode* head){
    if(!head || !head->next) return head;

    int swapped;
    struct listNode* curr;
    struct listNode* listed = NULL;

    do {
        swapped = 0;
        struct listNode* prev = NULL;
        curr = head;

        while(curr->next != listed){

            if(curr->val > curr->next->val){

                struct listNode* nextNode = curr->next;

                curr->next = nextNode->next;
                nextNode->next = curr;

                if(prev == NULL){
                    head = nextNode;
                } else {
                    prev->next = nextNode;
                }

                prev = nextNode;
                swapped = 1;
            }

            else {
                prev = curr;
                curr = curr->next;
            }
        }
        listed = curr;
    } while(swapped);

    return head;
}



struct listNode* insertionSortList(struct listNode* head) {
    if(head==NULL || head->next==NULL)return head;

    struct listNode* curr = head;
    struct listNode* sorted = NULL;

    while(curr){
        struct listNode* nextNode = curr->next;

        if(!sorted || curr->val <= sorted->val){
            curr->next = sorted;
            sorted = curr;
        }
        else{
            struct listNode* prev = sorted;
            while(prev->next && prev->next->val < curr->val){
                prev = prev->next;
            }
            curr->next=prev->next;
            prev->next=curr;
        }
        curr=nextNode;
    }
    return sorted;
}

struct listNode* reorderList(struct listNode* head){
    if(head==NULL || head->next==NULL) return head;

    struct listNode* slow = head;
    struct listNode* fast = slow;

    while(fast!=NULL && fast->next!=NULL){
        fast=fast->next->next;
        slow=slow->next;
    }

    struct listNode* prev = NULL;
    struct listNode* curr = slow->next;
    slow->next=NULL;

    while(curr){
        struct listNode* nextNode = curr->next;
        curr->next=prev;
        prev = curr;
        curr = nextNode;
    }

    struct listNode* first = head;
    struct listNode* second = prev;

    struct listNode* nextNodeforFirst;
    struct listNode* nextNodeforSecond;

    while(second){
        nextNodeforFirst = first->next;
        nextNodeforSecond = second->next;

        first->next = second;
        second->next = nextNodeforFirst;

        first = nextNodeforFirst;
        second = nextNodeforSecond;
    }
    return head;
};

void printList(){
    struct listNode* temp = head;
    while(temp){
        printf("%d ",temp->val);
        temp=temp->next;
    }
    printf("\n");
}

int main(){
    addNode(3);
    addNode(-1);
    addNode(5);
    addNode(3);
    addNode(4);
    addNode(0);
    printList();

    head = deleteDublicates(head);
    printList();

    head = insertionSortList(head);
    printList();

    head = reorderList(head);
    printList();

    head = sortList(head);
    printList();
}


