#ifndef UI_H
#define UI_H

#include "glib.h"
#include "gtk/gtk.h"


gboolean on_key_pressed(GtkEventControllerKey *controller,
							   guint keyval,
							   guint keycode,
							   GdkModifierType state,
							   gpointer user_data);

void on_button_clicked(GtkButton *button, gpointer user_data);
void on_search_changed(GtkSearchEntry *search_entry, gpointer user_data);

#endif
