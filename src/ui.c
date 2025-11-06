#include <gtk/gtk.h>
#include <gdk/gdk.h>
#include <glib.h>
#include <stdio.h>
#include <string.h>
#include "../include/ui.h"
#include "../include/app.h"
#include "../include/search.h"


gboolean on_key_pressed(
	GtkEventControllerKey* controller,
	guint keyval,
	guint keycode,
	GdkModifierType state,
	gpointer user_data)
{
	if (keyval == GDK_KEY_Escape)
	{
		GtkWidget* parent = gtk_event_controller_get_widget(GTK_EVENT_CONTROLLER(controller));
		GtkWidget* window = GTK_WIDGET(gtk_widget_get_root(parent));
		gtk_window_close(GTK_WINDOW(window));
		return GDK_EVENT_STOP;
	}

	return GDK_EVENT_PROPAGATE;
}

void on_button_clicked(GtkButton* button, gpointer user_data)
{
	Application* app = (Application*)g_object_get_data(G_OBJECT(button), "application");

	if (app && app->exec)
	{
		printf("Launching: %s\n", app->exec);
		g_spawn_command_line_async(app->exec, NULL);
		GtkWindow* window = GTK_WINDOW(gtk_widget_get_root(GTK_WIDGET(button)));
		gtk_window_close(GTK_WINDOW(window));
	}
}

void on_search_changed(GtkSearchEntry* entry, gpointer user_data)
{
	AppLauncherData* launcher_data = (AppLauncherData*)user_data;
	const char* search_text = gtk_editable_get_text(GTK_EDITABLE(entry));

	GtkWidget* child;
	while ((child = gtk_widget_get_first_child(launcher_data->results_box)) != NULL)
	{
		gtk_box_remove(GTK_BOX(launcher_data->results_box), child);
	}

	if (search_text == NULL || strlen(search_text) == 0)
	{
		return;
	}

	int button_count = 0;
	const int max_buttons = 10;

	for (guint i = 0; i < launcher_data->all_apps->len; i++)
	{
		if (button_count >= max_buttons)
		{
			break;
		}

		Application* app = (Application*)g_ptr_array_index(launcher_data->all_apps, i);

		if (string_matches(app->name, search_text))
		{
			GtkWidget* button = gtk_button_new_with_label(app->name);
			g_object_set_data(G_OBJECT(button), "application", app);
			g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), launcher_data);
			gtk_box_append(GTK_BOX(launcher_data->results_box), button);
			button_count++;
		}
	}
	
}
