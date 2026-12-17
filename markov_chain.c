#include <stdint.h>
#include "markov_chain.h"

/* Discard the incomplete interval so each remainder is equally likely. */
static size_t random_below (size_t limit)
{
  const size_t range = (size_t) RAND_MAX + 1;
  size_t draw;
  if (limit <= range)
  {
    const size_t cutoff = range - range % limit;
    do
    {
      draw = (size_t) rand ();
    }
    while (draw >= cutoff);
    return draw % limit;
  }

  /* One rand() call cannot cover larger ranges on every platform. */
  do
  {
    draw = 0;
    for (size_t bits = limit - 1; bits; bits >>= 1)
    {
      draw = (draw << 1) | random_below (2);
    }
  }
  while (draw >= limit);
  return draw;
}

static bool can_start (const MarkovChain *chain, const MarkovNode *node)
{
  return node->size_counter_list > 0 && !chain->is_last (node->deta);
}

MarkovNode *get_first_random_node (MarkovChain *chain)
{
  Node *candidate = chain->database->first;
  while (candidate && !can_start (chain, candidate->data))
  {
    candidate = candidate->next;
  }
  if (!candidate)
  {
    return NULL;
  }

  do
  {
    candidate = chain->database->first;
    for (size_t index = random_below (chain->database->size); index; index--)
    {
      candidate = candidate->next;
    }
  }
  while (!can_start (chain, candidate->data));

  return candidate->data;
}

MarkovNode *get_next_random_node (MarkovNode *node)
{
  if (!node || node->size_counter_list == 0)
  {
    return NULL;
  }

  size_t total = 0;
  for (size_t i = 0; i < node->size_counter_list; i++)
  {
    size_t frequency = node->counter_list[i].frequency;
    if (frequency > SIZE_MAX - total)
    {
      return NULL;
    }
    total += frequency;
  }
  if (total == 0)
  {
    return NULL;
  }

  size_t draw = random_below (total);
  for (size_t i = 0; i < node->size_counter_list; i++)
  {
    NextNodeCounter *transition = &node->counter_list[i];
    if (draw < transition->frequency)
    {
      return transition->markov_node;
    }
    draw -= transition->frequency;
  }
  return NULL;
}

void generate_random_sequence (MarkovChain *chain, MarkovNode *node,
                               int max_length)
{
  if (max_length <= 0)
  {
    return;
  }
  if (!node)
  {
    node = get_first_random_node (chain);
  }

  for (int length = 1; node; length++)
  {
    chain->print_func (node->deta);
    if (length == max_length || chain->is_last (node->deta))
    {
      break;
    }
    node = get_next_random_node (node);
  }
}

void free_markov_chain (MarkovChain **ptr_chain)
{
  if (!ptr_chain || !*ptr_chain)
  {
    return;
  }

  MarkovChain *chain = *ptr_chain;
  if (chain->database)
  {
    Node *node = chain->database->first;
    while (node)
    {
      Node *next = node->next;
      chain->free_data (node->data->deta);
      free (node->data->counter_list);
      free (node->data);
      free (node);
      node = next;
    }
    free (chain->database);
  }
  free (chain);
  *ptr_chain = NULL;
}

bool add_node_to_counter_list (MarkovNode *first, MarkovNode *second,
                               MarkovChain *chain)
{
  if (chain->is_last (first->deta))
  {
    return true;
  }

  for (size_t i = 0; i < first->size_counter_list; i++)
  {
    NextNodeCounter *transition = &first->counter_list[i];
    if (transition->markov_node == second)
    {
      if (transition->frequency == SIZE_MAX)
      {
        return false;
      }
      transition->frequency++;
      return true;
    }
  }

  size_t count = first->size_counter_list + 1;
  if (count > SIZE_MAX / sizeof (*first->counter_list))
  {
    return false;
  }
  NextNodeCounter *transitions =
      realloc (first->counter_list, count * sizeof (*transitions));
  if (!transitions)
  {
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    return false;
  }
  transitions[count - 1] = (NextNodeCounter) {second, 1};
  first->counter_list = transitions;
  first->size_counter_list = count;
  return true;
}

Node *get_node_from_database (MarkovChain *chain, void *data)
{
  if (!data)
  {
    return NULL;
  }
  for (Node *node = chain->database->first; node; node = node->next)
  {
    if (chain->comp_func (data, node->data->deta) == 0)
    {
      return node;
    }
  }
  return NULL;
}

Node *add_to_database (MarkovChain *chain, void *data)
{
  if (!data)
  {
    return NULL;
  }

  Node *existing = get_node_from_database (chain, data);
  if (existing)
  {
    return existing;
  }

  MarkovNode *node = calloc (1, sizeof (*node));
  if (!node)
  {
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    return NULL;
  }
  node->deta = chain->copy_func (data);
  if (!node->deta)
  {
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    free (node);
    return NULL;
  }
  if (add (chain->database, node))
  {
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    chain->free_data (node->deta);
    free (node);
    return NULL;
  }
  return chain->database->last;
}
