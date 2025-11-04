#include "LinkedList.h"

typedef void foid;

foid appendAtFront(LinkedList* ll, int data);
foid insertAtFront(LinkedList* ll, Node* n);
foid insertAtBack(LinkedList* ll, Node* n);
Node* nodeInit(int data);
LinkedList* llInit();
foid freeNode(Node* n);
foid freeList(LinkedList* list);
foid appendAtBack(LinkedList* ll, int data);
foid insertAtIndex(LinkedList*, Node*,int);
foid appendAtIndex(LinkedList* ll, int data, int index);
int linkedListNullCheck(LinkedList* ll);
foid deleteEndNode(LinkedList* ll);
foid printLinkedList(LinkedList* ll);
foid deleteFrontNode(LinkedList* ll);
LinkedList* llInit_n(Node* n);
void reverseLinkedListRecursive(LinkedList* ll);
Node* reverseLinkedListRecursiveHelper(Node* n);

int main()
{
	LinkedList* ll = llInit();
	appendAtFront(ll, 1);
	appendAtBack(ll, 2);
	appendAtFront(ll, -1);
	appendAtBack(ll,3);
	appendAtBack(ll,10);
	appendAtIndex(ll,5,4);
	deleteEndNode(ll);
	printLinkedList(ll);
	deleteFrontNode(ll);
	printLinkedList(ll);
	reverseLinkedListRecursive(ll);
	printLinkedList(ll);
	freeList(ll);
	return EXIT_SUCCESS;
}

foid appendAtFront(LinkedList* ll, int data)
{
	Node* nn = nodeInit(data);
	insertAtFront(ll,nn);
}

foid insertAtFront(LinkedList* ll, Node* n)
{
	if(ll -> end == NULL)
	{
		ll->end = n;
	}
       n -> next = ll -> start;
       ll -> start = n;
       ll->len++;
}

foid appendAtBack(LinkedList* ll, int data)
{
	Node* nn = nodeInit(data);
	insertAtBack(ll,nn);
}

foid insertAtBack(LinkedList* ll, Node* n)
{
	if(ll -> start == NULL)
	{
		ll -> start = n;
	}
	Node* temp = ll -> start;
	while(temp -> next != NULL)
	{
		temp = temp->next;
	}
	temp -> next = n;
	ll -> len++;
	n -> next = NULL;
}


Node* nodeInit(int data)
{
	Node* n = (Node*)malloc(sizeof(Node));
	if(n == NULL)
	{
		fprintf(stderr,"Error: Memory allocation for new node failed. Error in nodeInit. Returning NULL...\n");
		return NULL;
	}
	n -> next = NULL;
	n -> data = data;
	return n;
}

LinkedList* llInit()
{
	LinkedList* newList = (LinkedList*)malloc(sizeof(LinkedList));
	if(newList == NULL)
	{
		fprintf(stderr,"Error: Memory allocation for new Linked List failed. Error in llInit. Returning NULL...\n");
		return NULL;
	}
	newList -> len = 0;
	newList -> start = NULL;
	newList -> end = NULL;
	return newList;
}

// Returns list doesnt take one in
LinkedList* llInit_n(Node* n)
{
	LinkedList* newList = (LinkedList*)malloc(sizeof(LinkedList));
	if(newList == NULL)
	{
		fprintf(stderr,"Error: Memory allocation for new Linked List failed. Error in llInit. Returning NULL...\n");
		return NULL;
	}
	Node* temp = n;
	int counter = 0;
	while(temp -> next != NULL)
	{
		temp = temp -> next;
		counter++;
	}
	newList -> start = n;
	newList -> end = temp;
	newList -> len = counter;
	return newList;	
}

foid freeNode(Node* n)
{
	if(n == NULL)
	{
		fprintf(stderr,"Warning: Attempted to free NULL node. Error at function FreeNode.\n");
		return;
	}
	free(n);
}

foid freeList(LinkedList* list)
{
	Node* n = list -> start;
	Node* next = NULL;
	for(int i = 0; i < list -> len; i++)
	{
		if(n == NULL)
		{
			fprintf(stderr, "Warning: Less nodes than size indicated, error in freeList function.\n");
			return;
		}
		next = n -> next;
		freeNode(n);
		n = next;
		next = NULL;
	}
	free(list);	
}

foid insertAtIndex(LinkedList* ll, Node* n, int index)
{
	if(ll -> len < index)
	{
		fprintf(stderr,"Error:Invalid index. Index inserted longer than linked list. Error at insertAtIndex. Returning...");
		return;
	}
	if(!index)
	{
		insertAtFront(ll,n);
	}
	if(index < 0)
	{
		fprintf(stderr,"Error:Invalid index. Index inserted is a negative number. Error at insertAtIndex. Returning...");
		return;
	}
	if(linkedListNullCheck(ll))
	{
		fprintf(stderr,"Warning: Trying to insert node at specific index with empty Linked List. Node inserted at begginning. Error in insertAtIndex.\n");
		insertAtFront(ll,n);
		return;
	}
	Node* nn = ll -> start;
	for(int i = 0; i < index - 1; i++)
	{
		nn = nn -> next;
	}
	n -> next = nn -> next;
	nn -> next = n;
}

foid deleteFrontNode(LinkedList* ll)
{
	if(linkedListNullCheck(ll))
	{
		fprintf(stderr, "Warning: Trying to delete first node of empty linked list. Error in deleteFrontNode. Returning...\n");
		return;
	}
	Node* temp = ll->start;
	ll -> start = temp -> next;
	ll -> len--;
	freeNode(temp);
}

int linkedListNullCheck(LinkedList* ll)
{
	if(ll -> start == NULL || ll -> end == NULL || ll -> len == 0)
	{
		return 1;
	}
	return 0;
}

foid deleteEndNode(LinkedList* ll)
{
	if(linkedListNullCheck(ll))
	{
		fprintf(stderr,"Warning: Trying to delete last node of empty linked list. Error in deleteEndNode. Returning...\n");
	}
	Node* n = ll -> start;
	while(n -> next -> next != NULL)
	{
		n = n -> next;
	}
	ll--;
	freeNode(n -> next);
	n -> next = NULL;
}

foid appendAtIndex(LinkedList* ll, int data, int index)
{
	Node* nn = nodeInit(data);
	insertAtIndex(ll,nn,index);
}

foid printLinkedList(LinkedList* ll)
{
	Node* n = ll -> start;
	while(n != NULL)
	{
		printf("%d -> ",n->data);
		n = n -> next;	
	}
	printf("NULL\n");
}

void reverseLinkedList(LinkedList* ll)
{
	Node* head = ll -> start;
	Node* curr = ll -> start;
	Node* prev = NULL;
	Node* next = NULL;
	while(curr != NULL)
	{
		next = curr -> next;
		curr -> next = prev;
		prev = curr;
		curr = next;
	}
	ll -> start = prev;
	ll -> end = head;
}

void reverseLinkedListRecursive(LinkedList* ll)
{
	Node* head = ll -> start;
	Node* curr = ll -> start;
	ll -> start = reverseLinkedListRecursiveHelper(curr);
	ll -> end = head;	
}

Node* reverseLinkedListRecursiveHelper(Node* n)
{
	Node* newHead = n;
	if(n -> next != NULL)
	{
		newHead = reverseLinkedListRecursiveHelper(n->next);
		n -> next -> next = n;
	}
	n -> next = NULL;
	return newHead;	
}
