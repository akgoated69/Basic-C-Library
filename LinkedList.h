#ifndef LINKEDLIST
#define LINKEDLIST

#include <stdio.h>
#include <stdlib.h>

struct Node
{
	int data;
	struct Node* next;
};

typedef struct Node Node;

typedef struct
{
	Node* start;
	Node* end;
	size_t len;
} LinkedList;

#endif 
