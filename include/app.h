#ifndef APP_H
#define APP_H

#include <glib.h>
#include <gtk/gtk.h>

typedef struct
{
	char* name;
	char* path;
	char* exec;
} Application;

typedef struct 
{
	GPtrArray* all_apps;
	GtkWidget* results_box;
	GtkWidget* search_entry;
} AppLauncherData;

void application_free(gpointer data);
void activate(GtkApplication *app, gpointer user_data);

#endif
