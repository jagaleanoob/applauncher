#ifndef SEARCH_H
#define SEARCH_H

#include <glib.h>

gboolean string_matches(const char *haystack, const char *needle);
void search_applications(GPtrArray *app_arr);

#endif
