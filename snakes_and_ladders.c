#include "cli_args.h"
#include "markov_chain.h"

#define USAGE "Usage: snakes_and_ladders SEED COUNT\n"
#define EMPTY -1
#define BOARD_SIZE 100
#define MAX_GENERATION_LENGTH 60
#define DICE_MAX 6

typedef struct Cell
{
  int number;
  int ladder_to;
  int snake_to;
} Cell;

static const int transitions[][2] = {{13, 4},
                                     {85, 17},
                                     {95, 67},
                                     {97, 58},
                                     {66, 89},
                                     {87, 31},
                                     {57, 83},
                                     {91, 25},
                                     {28, 50},
                                     {35, 11},
                                     {8,  30},
                                     {41, 62},
                                     {81, 43},
                                     {69, 32},
                                     {20, 39},
                                     {33, 70},
                                     {79, 99},
                                     {23, 76},
                                     {15, 47},
                                     {61, 14}};

static void print_cell (const void *data)
{
  const Cell *cell = data;
  printf ("[%d]", cell->number);
  if (cell->ladder_to != EMPTY)
  {
    printf ("-ladder to %d", cell->ladder_to);
  }
  else if (cell->snake_to != EMPTY)
  {
    printf ("-snake to %d", cell->snake_to);
  }
  if (cell->number != BOARD_SIZE)
  {
    fputs (" -> ", stdout);
  }
}

static int compare_cells (const void *first, const void *second)
{
  const Cell *left = first;
  const Cell *right = second;
  return left->number - right->number;
}

static bool last_cell (const void *data)
{
  const Cell *cell = data;
  return cell->number == BOARD_SIZE;
}

static void *copy_cell (const void *data)
{
  const Cell *cell = data;
  Cell *copy = malloc (sizeof (*copy));
  if (copy)
  {
    *copy = *cell;
  }
  return copy;
}

static bool fill_database (MarkovChain *chain)
{
  Cell cells[BOARD_SIZE];
  MarkovNode *nodes[BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++)
  {
    cells[i] = (Cell) {i + 1, EMPTY, EMPTY};
  }

  for (size_t i = 0; i < sizeof (transitions) / sizeof (transitions[0]); i++)
  {
    int from = transitions[i][0];
    int to = transitions[i][1];
    if (from < to)
    {
      cells[from - 1].ladder_to = to;
    }
    else
    {
      cells[from - 1].snake_to = to;
    }
  }

  for (int i = 0; i < BOARD_SIZE; i++)
  {
    Node *node = add_to_database (chain, &cells[i]);
    if (!node)
    {
      return false;
    }
    nodes[i] = node->data;
  }

  for (int i = 0; i < BOARD_SIZE - 1; i++)
  {
    const Cell *cell = &cells[i];
    int jump = cell->ladder_to != EMPTY ? cell->ladder_to : cell->snake_to;
    if (jump != EMPTY)
    {
      if (!add_node_to_counter_list (nodes[i], nodes[jump - 1], chain))
      {
        return false;
      }
      continue;
    }
    for (int roll = 1; roll <= DICE_MAX && i + roll < BOARD_SIZE; roll++)
    {
      if (!add_node_to_counter_list (nodes[i], nodes[i + roll], chain))
      {
        return false;
      }
    }
  }
  return true;
}

int main (int argc, char *argv[])
{
  unsigned int seed;
  unsigned int count;
  if (argc != 3 || !parse_unsigned (argv[1], &seed)
      || !parse_unsigned (argv[2], &count))
  {
    fputs (USAGE, stderr);
    return EXIT_FAILURE;
  }

  MarkovChain *chain = malloc (sizeof (*chain));
  LinkedList *list = calloc (1, sizeof (*list));
  if (!chain || !list)
  {
    free (chain);
    free (list);
    fputs (ALLOCATION_ERROR_MESSAGE, stderr);
    return EXIT_FAILURE;
  }
  *chain = (MarkovChain) {
    .database = list,
    .print_func = print_cell,
    .comp_func = compare_cells,
    .free_data = free,
    .copy_func = copy_cell,
    .is_last = last_cell,
  };
  if (!fill_database (chain))
  {
    free_markov_chain (&chain);
    return EXIT_FAILURE;
  }

  srand (seed);
  MarkovNode *start = chain->database->first->data;
  for (unsigned int i = 0; i < count; i++)
  {
    printf ("Random Walk %u: ", i + 1);
    generate_random_sequence (chain, start, MAX_GENERATION_LENGTH);
    putchar ('\n');
  }
  free_markov_chain (&chain);
  return EXIT_SUCCESS;
}
