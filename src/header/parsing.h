#ifndef PARSING_H
#define PARSING_H

#include "common.h"

#define MAX_FIELD_LENGTH 100

/* Melakukan parsing per line */
void parseline(char* line, char fields[][MAX_FIELD_LENGTH], int maxFields);

#endif