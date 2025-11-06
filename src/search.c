#include <ctype.h>
#include <stdio.h>
#include <glib.h>
#include <string.h>
#include <dirent.h>
#include "../include/search.h"
#include "../include/app.h"


gboolean string_matches(const char* haystack, const char* needle)
{
	if (!haystack || !needle || strlen(needle) == 0)
	{
		return TRUE;
	}

	char* haystack_lower = g_utf8_strdown(haystack, -1);
	char* needle_lower = g_utf8_strdown(needle, -1);

	gboolean result = g_strstr_len(haystack_lower, -1, needle_lower) != NULL;

	g_free(haystack_lower);
	g_free(needle_lower);

	return result;
}

static char* strip_exec_parameters(const char* exec)
{
	if (!exec)
	{
		return NULL;
	}

	GString* result = g_string_new("");

	for (int i=0; exec[i] != '\0'; i++)
	{
		char c = exec[i];

		if (c == '%' && i+1 < strlen(exec))
		{
			char next = exec[i+1];
			if (next == 'f' || next == 'F' ||
				next == 'u' || next == 'U' ||
				next == 'i' || next == 'c' ||
				next == 'k' || next == '%')
			{
				i++;
				continue;
			}
		}
		g_string_append_c(result, c);
	}

	while (result->len > 0 && isspace(result->str[result->len-1]))
	{
		g_string_truncate(result, result->len-1);
	}

	char* trimmed = g_string_free(result, FALSE);
	return trimmed;
}

void search_applications(GPtrArray* apps_arr)
{
	const char* path = "/usr/share/applications";
	DIR* dir = opendir(path);

	if (dir == NULL)
	{
		perror("opendir");
		return;
	}

	struct dirent* entry;
	while ((entry = readdir(dir)) != NULL)
	{
		char* filename = entry->d_name;

		if (strlen(filename) >= 8 && 
			strcmp(filename + strlen(filename) - 8, ".desktop") == 0)
		{
			char full_path[512];
			snprintf(full_path, sizeof(full_path), "%s/%s", path, filename);

			FILE* fptr = fopen(full_path, "r");

			if (fptr == NULL)
			{
				fprintf(stderr, "Could not open file: %s", full_path);
				continue;
			}

			Application* new_app = g_malloc0(sizeof(Application));
			new_app->name = g_strndup(filename, strlen(filename)-8);
			new_app->path = g_strdup(full_path);
			new_app->exec = NULL;

			char buffer[1024];
			while (fgets(buffer, sizeof(buffer), fptr) != NULL)
			{
				buffer[strcspn(buffer, "\n")] = 0;

				if (g_str_has_prefix(buffer, "Exec="))
				{
					new_app->exec = strip_exec_parameters(buffer+5);
					printf("Loaded app: %s -> %s\n", new_app->name, new_app->exec);
					break;
				}
			}

			fclose(fptr);
			g_ptr_array_add(apps_arr, new_app);
		}
	}
	
	closedir(dir);
}
