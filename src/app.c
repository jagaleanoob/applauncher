#include <gtk/gtk.h>
#include <gtk4-layer-shell/gtk4-layer-shell.h>
#include <glib.h>
#include "../include/app.h"
#include "../include/ui.h"


void application_free(gpointer data)
{
	Application* app = (Application*)data;
	if (app)
	{
		g_free(app->name);
		g_free(app->path);
		g_free(app->exec);
		g_free(app);
	}
}

void activate(GtkApplication *app, gpointer user_data)
{
	GPtrArray* applications = (GPtrArray*)user_data;

	GtkWidget *window = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(window), "App Launcher");
	gtk_window_set_default_size(GTK_WINDOW(window), 610, 60);
	gtk_window_present(GTK_WINDOW(window));

	// GTK LAYER
	gtk_layer_init_for_window(GTK_WINDOW(window));
	gtk_layer_set_layer(GTK_WINDOW(window), GTK_LAYER_SHELL_LAYER_TOP);
	gtk_layer_set_anchor(GTK_WINDOW(window), GTK_LAYER_SHELL_EDGE_TOP, false);
	gtk_layer_set_keyboard_mode(GTK_WINDOW(window), GTK_LAYER_SHELL_KEYBOARD_MODE_ON_DEMAND);

	// Main container
	GtkWidget* main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
	gtk_widget_set_size_request(main_box, 600, 50);
	gtk_widget_set_margin_start(main_box, 5);
	gtk_widget_set_margin_end(main_box, 5);
	gtk_widget_set_margin_top(main_box, 5);
	gtk_widget_set_margin_bottom(main_box, 5);

	// Search entry
	GtkWidget* search_entry = gtk_search_entry_new();
	gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(search_entry), "Search applications...");
	gtk_widget_set_visible(search_entry, true);

	// Results box
	GtkWidget* results_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	gtk_widget_set_visible(results_box, true);

	// Launcher data structure for state
	AppLauncherData* launcher_data = g_malloc0(sizeof(AppLauncherData));
	launcher_data->all_apps = applications;
	launcher_data->results_box = results_box;
	launcher_data->search_entry = search_entry;

	g_signal_connect(search_entry, "search-changed", G_CALLBACK(on_search_changed), launcher_data);
	
	// Key Event Controller
	GtkEventController* key_event_controller = gtk_event_controller_key_new();
	gtk_widget_add_controller(search_entry, key_event_controller);
	g_signal_connect(key_event_controller, "key-pressed", G_CALLBACK(on_key_pressed), NULL);

	gtk_box_append(GTK_BOX(main_box), search_entry);
	gtk_box_append(GTK_BOX(main_box), results_box);

	gtk_window_set_child(GTK_WINDOW(window), main_box);
	gtk_widget_grab_focus(search_entry);

	g_object_set_data_full(G_OBJECT(window), "launcher_data", launcher_data, g_free);
}
