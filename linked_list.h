#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

typedef struct Node
{
  struct MarkovNode *data;
  struct Node *next;
} Node;

typedef struct LinkedList
{
  Node *first;
  Node *last;
  size_t size;
} LinkedList;

/* Append a node. The list is unchanged if allocation fails. */
int add (LinkedList *list, struct MarkovNode *data);

#endif
