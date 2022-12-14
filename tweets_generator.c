#include <stdlib.h>
#include <stdio.h>
#include "string.h"
#include "markov_chain.h"
#define ERROR "ERROR: "
#define FILE_OPEN_FAILED "Failed to open file.\n"
#define ARG_ERR "Usage: seed,num_of_tweets, path, words_to_read.\n"
#define NUM_ARG1 4
#define NUM_ARG2 5
#define MAX_LINE_LENGTH 1001
#define MAX_TWEET 20
#define DOT 46


typedef char *string;
/**"Printing the string inside the data of the markov_node"*/
static void print_string (const void *data)
{
  char *str_data = (char *) data;
  fprintf (stdout, "%s", str_data);
  if (str_data[strlen (str_data)-1]!=DOT)
  {
    fprintf (stdout, " ");
  }
}

/**"Comparing the 2 string inside the data of the markov_nodes"*/
static int compar_string (const void *str1, const void *str2)
{
  const char *p1_str = (const char *) str1;
  const char *p2_str = (const char *) str2;
  return (strcmp (p1_str, p2_str));
}

/**"Chack if the string inside the data of the markov_node end with dot"*/
static bool last_string (const void *str)
{
  const char *p_str = (const char *) str;
  size_t len = strlen (p_str);
  if (p_str[len - 1] == DOT)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

/**"allocating and coping the string"*/
static void *cpy_string (const void *src)
{
  const char *p_src = (const char *) src;
  size_t len = strlen (p_src);
  char *dst = malloc (len + 1);
  strcpy (dst, p_src);
  void *p_dst = (void *) dst;
  return p_dst;
}

/**"free the string"*/
static void free_string (void *src)
{
  char *p_src = (char *) src;
  free (p_src);
}

/**"randomis tweet generator"*/
static void start_tweet (MarkovChain *markov_chain, unsigned int num_of_tweets)
{
  unsigned int counter_of_tweets = 1;
  MarkovNode *first_node = NULL;
  while (counter_of_tweets <= num_of_tweets)
  {
    fprintf (stdout, "Tweet %d: ", counter_of_tweets);
    generate_random_sequence (markov_chain, first_node, MAX_TWEET-1);
    fprintf (stdout, "\n");
    counter_of_tweets++;
  }
}

/**"dealing with one line in the txt"*/
static int fill_helper (char *buffer, int words_to_read, MarkovChain
*markov_chain, int *p)
{
  char *word;
  char *next_word;
  Node *n;
  Node *n2;
  word = strtok (buffer, " \n");
  if (!word)
  {
    return 0;
  }
  n = add_to_database (markov_chain, word);
  if (!n)
  {
    return 1;
  }
  *p += 1;
  while ((word != NULL) && ((*p < words_to_read) || (!words_to_read)))
  {
    next_word = strtok (NULL, " \n");
    if (!next_word)
    {
      return 0;
    }
    n2 = add_to_database (markov_chain, next_word);
    if (!n2)
    {
      return 1;
    }
    *p += 1;
    if (!add_node_to_counter_list (n->data, n2->data, markov_chain))
    {
      return 1;
    }
    word = next_word;
    n = n2;
  }
  return 0;
}

/**"dealing with the txt and sent to database"*/
static int
fill_database (FILE *fp, int words_to_read, MarkovChain *markov_chain)
{
  int counter_of_words = 0;
  int *p = &counter_of_words;
  char buffer[MAX_LINE_LENGTH] = {0};
  if (buffer[0] == '\n')
  {
    return 0;
  }
  while ((fgets (buffer, MAX_LINE_LENGTH, fp)) &&
         ((counter_of_words <
           words_to_read) || (words_to_read == 0)))
  {
    if (fill_helper (buffer, words_to_read, markov_chain, p))
    {
      return 1;
    }
  }
  return 0;
}

int main (int argc, char *argv[])
{
  if (argc != NUM_ARG1 && argc != NUM_ARG2)
  {
    fprintf (stdout, ARG_ERR);
    return EXIT_FAILURE;
  }
  unsigned int seed = strtol (argv[1], NULL, 10);
  srand (seed);
  unsigned int num_of_tweets = strtol (argv[2], NULL, 10);
  int words_to_read = 0;
  if (argc == NUM_ARG2)
  {
    words_to_read = strtol (argv[4], NULL, 10);
  }
  FILE *f = fopen (argv[3], "r");
  if (!f)
  {
    fprintf (stdout, ERROR FILE_OPEN_FAILED);
    return EXIT_FAILURE;
  }
  MarkovChain (*markov_chain) = malloc (sizeof (MarkovChain));
  if (!markov_chain)
  {
    fclose (f);
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE CHAIN_ALLOC);
    return EXIT_FAILURE;
  }
  LinkedList (*l_l) = calloc (1, sizeof (LinkedList));
  if (!l_l)
  {
    fclose (f);
    free (markov_chain);
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE LINK_LIST_ALLOC);
    return EXIT_FAILURE;
  }
  markov_chain->database = l_l;
  markov_chain->print_func = print_string;
  markov_chain->comp_func = compar_string;
  markov_chain->free_data = free_string;
  markov_chain->copy_func = cpy_string;
  markov_chain->is_last = last_string;

  int data = fill_database (f, words_to_read, markov_chain);
  fclose (f);
  if (data)
  {
    free_markov_chain (&markov_chain);
    return EXIT_FAILURE;
  }
  start_tweet (markov_chain, num_of_tweets);
  free_markov_chain (&markov_chain);
  return EXIT_SUCCESS;
}