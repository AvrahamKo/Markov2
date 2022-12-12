#include <string.h> // For strlen(), strcmp(), strcpy()
#include "markov_chain.h"

#define MAX(X, Y) (((X) < (Y)) ? (Y) : (X))

#define EMPTY -1
#define BOARD_SIZE 100
#define MAX_GENERATION_LENGTH 60

#define DICE_MAX 6
#define NUM_OF_TRANSITIONS 20

/**
 * struct represents a Cell in the game board
 */
typedef struct Cell
{
    int number; // Cell number 1-100
    int ladder_to;  // ladder_to represents the jump of the ladder in case
    // \there is one from this square
    int snake_to;  // snake_to represents the jump of the snake in case
    // there \is one from this square
    //both ladder_to and snake_to should be -1 if the Cell doesn't have them
} Cell;

/**"Printing the number inside the data of the markov_node"*/
static void print_cell (const void *data)
{
  Cell *cell_data = (Cell *) data;
  if (cell_data->ladder_to > 0 || cell_data->snake_to > 0)
  {
    if (cell_data->ladder_to > cell_data->snake_to)
    {
      fprintf (stdout, " [%d]-ladder to %d ", cell_data->number,
               cell_data->ladder_to);
    }
    else
    {
      fprintf (stdout, " [%d]-snake to %d ", cell_data->number,
               cell_data->snake_to);
    }
  }
  else
  {
    fprintf (stdout, " [%d] ", cell_data->number);
  }
  if (cell_data->number != BOARD_SIZE)
  {
    fprintf (stdout,"->");
  }
}

/**"Comparing the 2 string inside the data of the markov_nodes"*/
static int compar_cell (const void *cell1, const void *cell2)
{
  const Cell *p1_str = (const Cell *) cell1;
  const Cell *p2_str = (const Cell *) cell2;
  return p1_str->number - p2_str->number;
}

/**"Chack if the number inside the data of the markov_node end with dot"*/
static bool last_cell (const void *str)
{
  const Cell *p_str = (const Cell *) str;
  if (p_str->number == BOARD_SIZE)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

/**"allocating and coping the cell"*/
static void *cpy_cell (const void *src)
{
  const Cell *p_src = (const Cell *) src;
  Cell *dst = malloc (sizeof (Cell));
  if (!dst)
  {
    return NULL;
  }
  dst->number = p_src->number;
  dst->ladder_to = p_src->ladder_to;
  dst->snake_to = p_src->snake_to;
  void *p_dst = (void *) dst;
  return p_dst;
}

/**"free the cell"*/
static void free_cell (void *src)
{
  Cell *p_src = (Cell *) src;
  free (p_src);
}

/**
 * startig to generais routs to the player
 */
static void start_game (MarkovChain *markov_chain, unsigned int num_of_routs)
{
  unsigned int counter_of_routs = 1;
  MarkovNode *first_node = markov_chain->database->first->data;
  while (counter_of_routs <= num_of_routs)
  {
    fprintf (stdout, "Random Walk %d:", counter_of_routs);
    generate_random_sequence (markov_chain, first_node,
                              MAX_GENERATION_LENGTH-1);
    fprintf (stdout, "\n");
    counter_of_routs++;
  }
}

/**
 * represents the transitions by ladders and snakes in the game
 * each tuple (x,y) represents a ladder from x to if x<y or a snake otherwise
 */
const int transitions[][2] = {{13, 4},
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

/** Error handler **/
static int handle_error (char *error_msg, MarkovChain **database)
{
  printf ("%s", error_msg);
  if (database != NULL)
  {
    free_markov_chain (database);
  }
  return EXIT_FAILURE;
}

/**
creating the first board
 */
static int create_board (Cell *cells[BOARD_SIZE])
{
  for (int i = 0; i < BOARD_SIZE; i++)
  {
    cells[i] = malloc (sizeof (Cell));
    if (cells[i] == NULL)
    {
      for (int j = 0; j < i; j++)
      {
        free (cells[j]);
      }
      handle_error (ALLOCATION_ERROR_MASSAGE, NULL);
      return EXIT_FAILURE;
    }
    *(cells[i]) = (Cell) {i + 1, EMPTY, EMPTY};
  }

  for (int i = 0; i < NUM_OF_TRANSITIONS; i++)
  {
    int from = transitions[i][0];
    int to = transitions[i][1];
    if (from < to)
    {
      cells[from - 1]->ladder_to = to;
    }
    else
    {
      cells[from - 1]->snake_to = to;
    }
  }
  return EXIT_SUCCESS;
}

/**
 * fills database
 * @param markov_chain
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
static int fill_database (MarkovChain *markov_chain)
{
  Cell *cells[BOARD_SIZE];
  if (create_board (cells) == EXIT_FAILURE)
  {
    return EXIT_FAILURE;
  }
  MarkovNode *from_node = NULL, *to_node = NULL;
  size_t index_to;
  for (size_t i = 0; i < BOARD_SIZE; i++)
  {
    add_to_database (markov_chain, cells[i]);
  }

  for (size_t i = 0; i < BOARD_SIZE; i++)
  {
    from_node = get_node_from_database (markov_chain, cells[i])->data;

    if (cells[i]->snake_to != EMPTY || cells[i]->ladder_to != EMPTY)
    {
      index_to = MAX(cells[i]->snake_to, cells[i]->ladder_to) - 1;
      to_node = get_node_from_database (markov_chain, cells[index_to])
          ->data;
      add_node_to_counter_list (from_node, to_node, markov_chain);
    }
    else
    {
      for (int j = 1; j <= DICE_MAX; j++)
      {
        index_to = ((Cell *) (from_node->deta))->number + j - 1;
        if (index_to >= BOARD_SIZE)
        {
          break;
        }
        to_node = get_node_from_database (markov_chain, cells[index_to])
            ->data;
        add_node_to_counter_list (from_node, to_node, markov_chain);
      }
    }
  }
  // free temp arr
  for (size_t i = 0; i < BOARD_SIZE; i++)
  {
    free (cells[i]);
  }
  return EXIT_SUCCESS;
}

/**
 * @param argc num of arguments
 * @param argv 1) Seed
 *             2) Number of sentences to generate
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
int main (int argc, char *argv[])
{
  if (argc != 3)
  {
    fprintf (stdout, "ARG_ERR");
    return EXIT_FAILURE;
  }
  unsigned int seed = strtol (argv[1], NULL, 10);
  srand (seed);
  unsigned int num_of_routs = strtol (argv[2], NULL, 10);
  MarkovChain (*markov_chain) = malloc (sizeof (MarkovChain));
  if (!markov_chain)
  {
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE CHAIN_ALLOC);
    return EXIT_FAILURE;
  }
  LinkedList (*l_l) = calloc (1, sizeof (LinkedList));
  if (!l_l)
  {
    free (markov_chain);
    fprintf (stdout, ALLOCATION_ERROR_MASSAGE LINK_LIST_ALLOC);
    return EXIT_FAILURE;
  }
  markov_chain->database = l_l;
  markov_chain->print_func = print_cell;
  markov_chain->comp_func = compar_cell;
  markov_chain->free_data = free_cell;
  markov_chain->copy_func = cpy_cell;
  markov_chain->is_last = last_cell;
  int data = fill_database (markov_chain);
  if (data)
  {
    free_markov_chain (&markov_chain);
    return EXIT_FAILURE;
  }
  start_game (markov_chain, num_of_routs);
  free_markov_chain (&markov_chain);
  return EXIT_SUCCESS;

}
