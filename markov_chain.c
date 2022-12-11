#include "markov_chain.h"
//#include "string.h"

int get_random_number (int max_number)
{
  return rand () % max_number;
}

MarkovNode* get_first_random_node(MarkovChain *markov_chain)
{
  int i;
  //size_t len;
  Node *node;
  do
  {
    node = markov_chain->database->first;
    i = get_random_number (markov_chain->database->size);
    for (int j = 0; j < i; j++)
    {
      node = node->next;
    }
  }
  while (markov_chain->is_last(node->data->deta));
  //while (word[len - 1] == DOT);
  return node->data;
}

MarkovNode* get_next_random_node(MarkovNode *state_struct_ptr)
{
  int freq = 0;
  int freq2 = 0;
  for (int k = 0; k < state_struct_ptr->size_counter_list; k++)
  {
    freq += (state_struct_ptr->counter_list[k]).frequency;
  }
  int i = get_random_number (freq);
  for (int k = 0; k < state_struct_ptr->size_counter_list; k++)
  {
    freq2 += state_struct_ptr->counter_list[k].frequency;
    if (freq2 > i)
    {
      return state_struct_ptr->counter_list[k].markov_node;
    }
  }
  return NULL;
}

void generate_random_sequence(MarkovChain *markov_chain, MarkovNode *
first_node, int max_length)
{
  if (!first_node)
  {
    first_node = get_first_random_node (markov_chain);
  }
  void *cur_word = first_node->deta;
  //char *cur_word = first_node->deta;
  int num_of_words = 1;
  markov_chain->print_func(cur_word);
  //fprintf (stdout, " %s", cur_word);
  while (num_of_words <= max_length)
  {
    first_node = get_next_random_node (first_node);
    cur_word = first_node->deta;
    markov_chain->print_func(cur_word);
    //fprintf (stdout, " %s", cur_word);
    num_of_words++;
    if (markov_chain->is_last(first_node->deta))
    {
      break;
    }
    //if (cur_word[strlen (cur_word) - 1] == DOT)
    //{
    //  break;
    //}
  }
  fprintf (stdout, "\n");
}

void free_markov_chain (MarkovChain **ptr_chain)
{
  Node *cur = (*ptr_chain)->database->first;
  while ((*ptr_chain)->database->size)
  {
    if (cur->data->deta)
    {
      (*ptr_chain)->free_data(cur->data->deta);
    }
    if (cur->data->counter_list)
    {
      free (cur->data->counter_list);
    }
    if (cur->data)
    {
      free (cur->data);
    }
    if (cur->next)
    {
      (*ptr_chain)->database->first = (*ptr_chain)->database->first->next;
      free (cur);
      cur = (*ptr_chain)->database->first;
      (*ptr_chain)->database->size--;
    }
    else
    {
      free (cur);
      (*ptr_chain)->database->size--;
    }
  }
  if ((*ptr_chain)->database)
  {
    free ((*ptr_chain)->database);
  }
  if (*ptr_chain)
  {
    free (*ptr_chain);
  }
}

bool add_node_to_counter_list(MarkovNode *first_node, MarkovNode
*second_node, MarkovChain *markov_chain)
{
  if (markov_chain->is_last(first_node->deta))
  {
    return 1;
  }
  int j = sizeof (NextNodeCounter);
  if (!first_node->counter_list)//if counter list is empty
  {
    first_node->counter_list = malloc (j);
    if (!first_node->counter_list)
    {
      fprintf (stdout, ALLOCATION_ERROR_MASSAGE COUNTER_ALLOC);
      return 0;
    }
    first_node->counter_list[0].frequency = 1;
    first_node->counter_list[0].markov_node = second_node;
    first_node->size_counter_list++;
    return 1;
  }
  else//if counter list is NOT empty
  {
    for (int i = 0; i < first_node->size_counter_list; i++)
    {
      if (first_node->counter_list[i].markov_node == second_node)
      {
        first_node->counter_list[i].frequency++;
        return 1;
      }
    }
    if (!(first_node->counter_list = realloc
        (first_node->counter_list,
         (1 + first_node->size_counter_list) * j)))
    {
      fprintf (stdout, ALLOCATION_ERROR_MASSAGE COUNTER_ALLOC);
      return 0;
    }
    else
    {
      first_node->counter_list
      [(first_node->size_counter_list)].frequency = 1;
      first_node->counter_list
      [(first_node->size_counter_list)].markov_node = second_node;
      first_node->size_counter_list++;
      return 1;
    }
  }
}

Node* get_node_from_database(MarkovChain *markov_chain, void *data_ptr)
{
  if (!data_ptr)
  {
    return NULL;
  }
  if (!markov_chain->database->size)
  {
    return NULL;
  }
  Node *cur_nude = markov_chain->database->first;
  while (cur_nude)
  {
    if (!(markov_chain->comp_func(data_ptr, cur_nude->data->deta)))
    {
      return cur_nude;
    }
    cur_nude = cur_nude->next;
  }
  return NULL;
}

Node* add_to_database(MarkovChain *markov_chain, void *data_ptr)
{
  Node *node = get_node_from_database (markov_chain, data_ptr);
  if (node)
  {
    return node;
  }
  MarkovNode *new_markov_node = malloc (sizeof (MarkovNode));
  if (!new_markov_node)
  {
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE MARKOV_NODE_ALLOC);
    return NULL;
  }
  new_markov_node->deta = markov_chain->copy_func(data_ptr);
  if (!new_markov_node->deta)
  {
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE NAME_ALLOC);
    free (new_markov_node);
    return NULL;
  }
  new_markov_node->counter_list = NULL;
  new_markov_node->size_counter_list = 0;
  if (add (markov_chain->database, new_markov_node))
  {
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE NODE_ALLOC);
    markov_chain->free_data(new_markov_node->deta);
    free (new_markov_node);
    return NULL;
  }
  return markov_chain->database->last;
}

