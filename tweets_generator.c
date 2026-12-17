#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include "cli_args.h"
#include "markov_chain.h"

#define USAGE "Usage: tweets_generator SEED COUNT CORPUS [WORD_LIMIT]\n"
#define MAX_TWEET 20

static bool last_string (const void *data)
{
  const char *word = data;
  size_t length = strlen (word);
  return length > 0 && word[length - 1] == '.';
}

static void print_string (const void *data)
{
  fputs (data, stdout);
  if (!last_string (data))
  {
    putchar (' ');
  }
}

static int compare_strings (const void *first, const void *second)
{
  return strcmp (first, second);
}

static void *copy_string (const void *data)
{
  size_t size = strlen (data) + 1;
  char *copy = malloc (size);
  if (copy)
  {
    memcpy (copy, data, size);
  }
  return copy;
}

static bool fill_database (FILE *file, unsigned int remaining, MarkovChain *chain)
{
  const bool limited = remaining != 0;
  size_t capacity = 64;
  size_t length = 0;
  char *word = malloc (capacity);
  if (!word)
  {
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    return false;
  }

  bool success = true;
  Node *previous = NULL;
  int ch;
  do
  {
    ch = fgetc (file);
    if (ch == '\0')
    {
      fputs ("Error: the corpus must be a plain-text file.\n", stderr);
      success = false;
      break;
    }
    if (ch != EOF && !isspace (ch))
    {
      if (length == capacity - 1)
      {
        char *larger = capacity <= SIZE_MAX / 2
                       ? realloc (word, capacity * 2) : NULL;
        if (!larger)
        {
          fputs (ALLOCATION_ERROR_MESSAGE, stderr);
          success = false;
          break;
        }
        word = larger;
        capacity *= 2;
      }
      word[length++] = (char) ch;
      continue;
    }
    if (length > 0)
    {
      word[length] = '\0';
      Node *current = add_to_database (chain, word);
      if (!current || (previous && !add_node_to_counter_list (
                          previous->data, current->data, chain)))
      {
        success = false;
        break;
      }
      previous = current;
      length = 0;
      if (limited && --remaining == 0)
      {
        break;
      }
    }
    if (ch == '\n')
    {
      previous = NULL;
    }
  }
  while (ch != EOF);

  if (ferror (file))
  {
    fputs ("Error: failed to read the corpus.\n", stderr);
    success = false;
  }
  free (word);
  return success;
}

int main (int argc, char *argv[])
{
  unsigned int seed;
  unsigned int count;
  unsigned int word_limit = 0;
  if ((argc != 4 && argc != 5) || !parse_unsigned (argv[1], &seed)
      || !parse_unsigned (argv[2], &count)
      || (argc == 5 && !parse_unsigned (argv[4], &word_limit)))
  {
    fputs (USAGE, stderr);
    return EXIT_FAILURE;
  }

  FILE *file = fopen (argv[3], "r");
  if (!file)
  {
    perror (argv[3]);
    return EXIT_FAILURE;
  }

  MarkovChain *chain = malloc (sizeof (*chain));
  LinkedList *list = calloc (1, sizeof (*list));
  if (!chain || !list)
  {
    fclose (file);
    free (chain);
    free (list);
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    return EXIT_FAILURE;
  }
  *chain = (MarkovChain) {
    .database = list,
    .print_func = print_string,
    .comp_func = compare_strings,
    .free_data = free,
    .copy_func = copy_string,
    .is_last = last_string,
  };

  bool loaded = fill_database (file, word_limit, chain);
  fclose (file);
  if (!loaded)
  {
    free_markov_chain (&chain);
    return EXIT_FAILURE;
  }

  srand (seed);
  if (count > 0)
  {
    MarkovNode *start = get_first_random_node (chain);
    if (!start)
    {
      fputs ("Error: the corpus contains no usable word transitions.\n", stderr);
      free_markov_chain (&chain);
      return EXIT_FAILURE;
    }
    for (unsigned int i = 0; i < count; i++)
    {
      printf ("Tweet %u: ", i + 1);
      generate_random_sequence (chain, start, MAX_TWEET);
      putchar ('\n');
      start = NULL;
    }
  }
  free_markov_chain (&chain);
  return EXIT_SUCCESS;
}
