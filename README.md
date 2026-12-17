# Markov2

Markov2 was written as an exercise for a course at the Hebrew University of Jerusalem. It uses the same Markov chain implementation in C to generate short, tweet-like sentences and simulate games of Snakes and Ladders.

A Markov chain chooses the next step based on the current one. In the text generator, a step is a word, and words that followed it more often in the source text are more likely to come next. In the board simulation, a step is a square. The next square comes from a die roll or from the snake or ladder on that square.

## Build

With a C99 compiler and GNU Make installed, run this from the repository root.

```sh
make
```

Use `make tweets` or `make snake` to build one program, and `make clean` to remove the executables. On Windows with Cygwin or MSYS2, use `make EXEEXT=.exe` and `make clean EXEEXT=.exe`.

## Generate text

Give the program a plain-text file, a random seed, and the number of lines to generate. The optional final argument limits how many words it reads. Omitting it or passing `0` reads the whole file.

```sh
printf 'Hello world.\n' > corpus.txt
./tweets_generator 42 2 corpus.txt
```

```text
Tweet 1: Hello world.
Tweet 2: Hello world.
```

The generator learns transitions within each input line. It stops a generated line at a word ending in a period, a word with no known successor, or 20 words. For text generation, the input must contain at least one usable pair of consecutive words.

## Simulate Snakes and Ladders

The first argument is the random seed and the second is the number of walks. Each walk starts at square 1 and stops at square 100 or after 60 squares have been printed.

```sh
./snakes_and_ladders 42 2
```

Both programs repeat their output when run with the same arguments and build on the same platform.

## Code layout

- [`markov_chain.c`](markov_chain.c) stores states and samples transitions by frequency. The callers supply functions for copying, comparing, printing, and identifying terminal states.
- [`linked_list.c`](linked_list.c) holds the chain's states.
- [`tweets_generator.c`](tweets_generator.c) builds a chain from a text file.
- [`snakes_and_ladders.c`](snakes_and_ladders.c) builds a chain from the board and prints random walks.
