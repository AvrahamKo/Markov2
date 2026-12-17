#include <stdlib.h>
#include "linked_list.h"

int add (LinkedList *list, struct MarkovNode *data)
{
  Node *node = malloc (sizeof (*node));
  if (!node)
  {
    return 1;
  }
  *node = (Node) {data, NULL};
  if (list->last)
  {
    list->last->next = node;
  }
  else
  {
    list->first = node;
  }
  list->last = node;
  list->size++;
  return 0;
}
