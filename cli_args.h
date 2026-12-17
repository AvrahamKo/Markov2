#ifndef CLI_ARGS_H
#define CLI_ARGS_H

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

static bool parse_unsigned (const char *text, unsigned int *result)
{
  if (*text < '0' || *text > '9')
  {
    return false;
  }
  char *end;
  errno = 0;
  unsigned long value = strtoul (text, &end, 10);
  if (errno == ERANGE || *end != '\0' || value > UINT_MAX)
  {
    return false;
  }
  *result = (unsigned int) value;
  return true;
}

#endif
