CFLAGS ?= -std=c99 -Wall -Wextra -Wvla
COMMON = markov_chain.c linked_list.c
HEADERS = markov_chain.h linked_list.h cli_args.h

.PHONY: all tweets snake clean
all: tweets snake
tweets: tweets_generator$(EXEEXT)
snake: snakes_and_ladders$(EXEEXT)

tweets_generator$(EXEEXT): tweets_generator.c $(COMMON) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) tweets_generator.c $(COMMON) $(LDLIBS) -o $@

snakes_and_ladders$(EXEEXT): snakes_and_ladders.c $(COMMON) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) snakes_and_ladders.c $(COMMON) $(LDLIBS) -o $@

clean:
	$(RM) tweets_generator$(EXEEXT) snakes_and_ladders$(EXEEXT)
