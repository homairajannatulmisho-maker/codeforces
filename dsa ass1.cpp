#include<stdio.h>
#include<stdlib.h>
using namespace std;

struct Node
{
    int data;
    struct Node* next;
};
typedef struct Node node;


void menu();
node* createNode();
void printList(node* head);
node* insert_head(node* head, node* nn);
node* insert_tail(node* head, node* nn);
node* insertAtNthPosition(node* head, node* nn, int n, int position);
node* delete_head(node *head);
int ListSize(node* head);
node* delete_tail(node *head);
node* delete_nth(node *head, int n, int position);


node* update_node(node* head, int position, int newValue);
void reverse_display(node* head);
node* search_modify(node* head, int key);

int main()
{
    node* head = NULL;
    node* nn;
    int choice;

    menu();
    scanf("%d",&choice);

    while(choice != 0)
    {
        if(choice == 1)
        {
            printList(head);
        }
        else if(choice == 2)
        {
            nn = createNode();
            head = insert_head(head, nn);
        }
        else if(choice == 3)
        {
            nn = createNode();
            head = insert_tail(head, nn);
        }
        else if(choice == 4)
        {
            printf("List Size: %d\n\n", ListSize(head));
        }
        else if(choice == 5)
        {
            int pos;
            nn = createNode();
            printf("Enter position: ");
            scanf("%d",&pos);
            head = insertAtNthPosition(head, nn, ListSize(head), pos);
        }
        else if(choice == 6)
        {
            head = delete_head(head);
        }
        else if(choice == 7)
        {
            head = delete_tail(head);
        }
        else if(choice == 8)
        {
            int pos, val;
            printf("Enter position: ");
            scanf("%d",&pos);
            printf("Enter new value: ");
            scanf("%d",&val);
            head = update_node(head, pos, val);
            printList(head);
        }
        else if(choice == 9)
        {
            printf("Reversed List:\n");
            reverse_display(head);
            printf("\n\n");
        }
        else if(choice == 10)
        {
            int key;
            printf("Enter key to search: ");
            scanf("%d",&key);
            head = search_modify(head, key);
            printList(head);
        }
        else
        {
            printf("Invalid Choice!\n");
        }

        menu();
        scanf("%d",&choice);
    }

    printf("Exit Program...\n");
    return 0;
}


void menu()
{
    printf("\nUpdate the Node Value in the Linked List\n");
    printf("1) Print List\n");
    printf("2) Insert at Head\n");
    printf("3) Insert at Tail\n");
    printf("4) List Size\n");
    printf("5) Insert at Nth Position\n");
    printf("6) Delete Head\n");
    printf("7) Delete Tail\n");
    printf("8) Update Node Value\n");
    printf("9) Reverse Display List\n");
    printf("10) Search & Modify List\n");
    printf("0) Exit\n");
    printf("Enter your choice: ");
}


node* createNode()
{
    node* nn = new node();
    printf("Enter data: ");
    scanf("%d",&nn->data);
    nn->next = NULL;
    return nn;
}


void printList(node* head)
{
    node* temp = head;
    printf("List: ");
    if(temp == NULL)
    {
        printf("Empty");
    }
    else
    {
        while(temp != NULL)
        {
            printf("%d ", temp->data);
            temp = temp->next;
        }
    }
    printf("\n\n");
}

node* insert_head(node* head, node* nn)
{
    nn->next = head;
    return nn;
}


node* insert_tail(node* head, node* nn)
{
    if(head == NULL)
        return nn;

    node* temp = head;
    while(temp->next != NULL)
        temp = temp->next;

    temp->next = nn;
    return head;
}


node* insertAtNthPosition(node* head, node* nn, int n, int pos)
{
    if(pos == 1)
        return insert_head(head, nn);

    node* temp = head;
    int i = 1;

    while(i < pos-1)
    {
        temp = temp->next;
        i++;
    }
    nn->next = temp->next;
    temp->next = nn;
    return head;
}


node* delete_head(node* head)
{
    if(head == NULL) return NULL;
    node* temp = head;
    head = head->next;
    delete(temp);
    return head;
}


int ListSize(node* head)
{
    int c = 0;
    while(head != NULL)
    {
        c++;
        head = head->next;
    }
    return c;
}

node* delete_tail(node* head)
{
    if(head == NULL || head->next == NULL)
        return delete_head(head);

    node* temp = head;
    while(temp->next->next != NULL)
        temp = temp->next;

    delete(temp->next);
    temp->next = NULL;
    return head;
}


node* delete_nth(node* head, int n, int pos)
{
    if(pos == 1)
        return delete_head(head);

    node* temp = head;
    int i = 1;

    while(i < pos-1)
    {
        temp = temp->next;
        i++;
    }
    node* del = temp->next;
    temp->next = del->next;
    delete(del);
    return head;
}


node* update_node(node* head, int pos, int val)
{
    if(head == NULL) return head;

    node* temp = head;
    int i = 1;

    do
    {
        if(i == pos)
        {
            temp->data = val;
            return head;
        }
        temp = temp->next;
        i++;
    } while(temp != NULL);

    printf("Invalid position!\n");
    return head;
}

void reverse_display(node* head)
{
    if(head == NULL) return;
    reverse_display(head->next);
    printf("%d ", head->data);
}


node* search_modify(node* head, int key)
{
    int arr[100], i = 0;
    node* temp = head;

    if(temp != NULL)
    {
        do
        {
            arr[i++] = temp->data;
            temp = temp->next;
        } while(temp != NULL);
    }

    int low = 0, high = i-1, mid, found = 0;

    do
    {
        if(low > high) break;
        mid = (low + high) / 2;

        if(arr[mid] == key)
        {
            found = 1;
            break;
        }
        else if(key < arr[mid])
            high = mid - 1;
        else
            low = mid + 1;

    } while(low <= high);

    if(found)
    {
        printf("Key is found. Deleting...\n");
        head = delete_nth(head, i, mid+1);
    }
    else
    {
        printf("Key not found. Inserting at the end...\n");
        node* nn = new node();
        nn->data = key;
        nn->next = NULL;
        head = insert_tail(head, nn);
    }
    return head;
}
