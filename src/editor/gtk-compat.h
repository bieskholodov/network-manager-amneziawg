/* SPDX-License-Identifier: GPL-2.0-or-later
 * Small GTK 3/4 compatibility layer for the connection editor.
 */
#pragma once

#include <gtk/gtk.h>

static inline const char *
entry_get_text (GtkWidget *w)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	return gtk_editable_get_text (GTK_EDITABLE (w));
#else
	return gtk_entry_get_text (GTK_ENTRY (w));
#endif
}

static inline void
entry_set_text (GtkWidget *w, const char *text)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_editable_set_text (GTK_EDITABLE (w), text);
#else
	gtk_entry_set_text (GTK_ENTRY (w), text);
#endif
}

static inline void
entry_set_width_chars (GtkWidget *w, int chars)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_editable_set_width_chars (GTK_EDITABLE (w), chars);
#else
	gtk_entry_set_width_chars (GTK_ENTRY (w), chars);
#endif
}

static inline void
box_append (GtkWidget *box, GtkWidget *child)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_box_append (GTK_BOX (box), child);
#else
	gtk_container_add (GTK_CONTAINER (box), child);
#endif
}

static inline void
label_set_wrap (GtkWidget *label, gboolean wrap)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_label_set_wrap (GTK_LABEL (label), wrap);
#else
	gtk_label_set_line_wrap (GTK_LABEL (label), wrap);
#endif
}

static inline void
list_box_append (GtkWidget *list, GtkWidget *row)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_list_box_append (GTK_LIST_BOX (list), row);
#else
	gtk_container_add (GTK_CONTAINER (list), row);
#endif
}

static inline void
widget_add_class (GtkWidget *widget, const char *name)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_widget_add_css_class (widget, name);
#else
	gtk_style_context_add_class (gtk_widget_get_style_context (widget), name);
#endif
}

static inline void
widget_remove_class (GtkWidget *widget, const char *name)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_widget_remove_css_class (widget, name);
#else
	gtk_style_context_remove_class (gtk_widget_get_style_context (widget), name);
#endif
}

static inline GtkWidget *
button_new_from_icon (const char *name)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	GtkWidget *button = gtk_button_new ();
	gtk_button_set_child (GTK_BUTTON (button), gtk_image_new_from_icon_name (name));
	return button;
#else
	return gtk_button_new_from_icon_name (name, GTK_ICON_SIZE_BUTTON);
#endif
}

static inline void
menu_button_set_icon (GtkWidget *button, const char *name)
{
	GtkWidget *image = gtk_image_new_from_icon_name (name
#if !GTK_CHECK_VERSION(4, 0, 0)
	                                                  , GTK_ICON_SIZE_BUTTON
#endif
	                                                  );
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_menu_button_set_child (GTK_MENU_BUTTON (button), image);
#else
	gtk_button_set_image (GTK_BUTTON (button), image);
#endif
}

static inline void
popover_set_child (GtkWidget *popover, GtkWidget *child)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_popover_set_child (GTK_POPOVER (popover), child);
#else
	gtk_container_add (GTK_CONTAINER (popover), child);
#endif
}

static inline void
list_box_row_set_child (GtkWidget *row, GtkWidget *child)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_list_box_row_set_child (GTK_LIST_BOX_ROW (row), child);
#else
	gtk_container_add (GTK_CONTAINER (row), child);
#endif
}

static inline void
frame_set_child (GtkWidget *frame, GtkWidget *child)
{
#if GTK_CHECK_VERSION(4, 0, 0)
	gtk_frame_set_child (GTK_FRAME (frame), child);
#else
	gtk_container_add (GTK_CONTAINER (frame), child);
#endif
}
