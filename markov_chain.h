#ifndef _MARKOV_CHAIN_H
#define _MARKOV_CHAIN_H

#include "linked_list.h"
#include <stdio.h>  // For printf(), sscanf()
#include <stdlib.h> // For exit(), malloc()
#include <stdbool.h> // for bool

#define ALLOCATION_ERROR_MASSAGE "Allocation failure: "\
"Failed to allocate new memory\n"
#define DOT 46
#define CHAIN_ALLOC " NO MEMORY FOR CHAIN \n"
#define LINK_LIST_ALLOC " NO MEMORY FOR LINK LIST \n"
#define NODE_ALLOC " NO MEMORY FOR NODE \n"
#define MARKOV_NODE_ALLOC " NO MEMORY FOR MARKOV NODE \n"
#define NAME_ALLOC " NO MEMORY FOR NAME \n"
#define COUNTER_ALLOC " NO MEMORY FOR COUNTER_LIST \n"

/***************************/
/*   insert typedefs here  */
/***************************/

typedef void (*print_data) (const void *);
typedef int (*cmp_data) (const void *, const void *);
typedef void (*free_data) (void *);
typedef void *(*copy_data) (const void *);
typedef void (*print_data) (const void *);
typedef bool (*last_data) (const void *);

/***************************/



/***************************/
/*        STRUCTS          */
/***************************/

typedef struct MarkovNode
{
    struct NextNodeCounter *counter_list;
    void *deta;
    int size_counter_list;
} MarkovNode;

typedef struct NextNodeCounter
{
    struct MarkovNode *markov_node;
    int frequency;
} NextNodeCounter;

typedef struct MarkovChain
{
    LinkedList *database;
    print_data print_func;
    cmp_data comp_func;
    free_data free_data;
    copy_data copy_func;
    last_data is_last;
} MarkovChain;

/**
 * Get one random state from the given markov_chain's database.
 * @param markov_chain
 * @return
 */
MarkovNode *get_first_random_node (MarkovChain *markov_chain);

/**
 * Choose randomly the next state, depend on it's occurrence frequency.
 * @param state_struct_ptr MarkovNode to choose from
 * @return MarkovNode of the chosen state
 */
MarkovNode *get_next_random_node (MarkovNode *state_struct_ptr);

/**
 * Receive markov_chain, generate and print random sentence out of it. The
 * sentence most have at least 2 words in it.
 * @param markov_chain
 * @param first_node markov_node to start with, if NULL- choose a random
 * markov_node
 * @param  max_length maximum length of chain to generate
 */
void generate_random_sequence (MarkovChain *markov_chain, MarkovNode *
first_node, int max_length);

/**
 * Free markov_chain and all of it's content from memory
 * @param markov_chain markov_chain to free
 */
void free_markov_chain (MarkovChain **markov_chain);

/**
 * Add the second markov_node to the counter list of the first markov_node.
 * If already in list, update it's counter value.
 * @param first_node
 * @param second_node
 * @param markov_chain
 * @return success/failure: true if the process was successful, false if in
 * case of allocation error.
 */
bool add_node_to_counter_list (MarkovNode *first_node, MarkovNode
*second_node, MarkovChain *markov_chain);

/**
* Check if data_ptr is in database. If so, return the markov_node
 * wrapping it in
 * the markov_chain, otherwise return NULL.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the state to look for
 * @return Pointer to the Node wrapping given state, NULL if state not in
 * database.
 */
Node *get_node_from_database (MarkovChain *markov_chain, void *data_ptr);

/**
* If data_ptr in markov_chain, return it's node. Otherwise, create new
 * node, add to end of markov_chain's database and return it.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the state to look for
 * @return node wrapping given data_ptr in given chain's database
 */
Node *add_to_database (MarkovChain *markov_chain, void *data_ptr);

#endif /* _MARKOV_CHAIN_H */
