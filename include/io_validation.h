#ifndef IO_VALIDATION_H
#define IO_VALIDATION_H

#include <stddef.h>
#include "movies.h"

int is_valid_weekday(int weekday);
int is_valid_audience(int audience);
Movie *validate_existing_movie(MovieCatalog *catalog, int movie_id);

#endif
