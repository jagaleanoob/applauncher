#include <gtk/gtk.h>
#include "../include/search.h"
#include "../include/app.h"


int main(int argc, char** argv)
{
	GtkApplication *app;
	int status;

	// Load applications into array
	GPtrArray* applications = g_ptr_array_new_with_free_func(application_free);
	search_applications(applications);
	printf("Loaded %u applications\n", applications->len);
	
	app = gtk_application_new("org.applauncher.app", G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(app, "activate", G_CALLBACK(activate), applications);

	status = g_application_run(G_APPLICATION(app), argc, argv);

	g_ptr_array_unref(applications);
	g_object_unref(app);
	
	return status;
}
