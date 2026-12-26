#include <gtk/gtk.h>

/* GTK 2 has no window scaling: fonts follow Xft DPI but sizes stay in device
 * pixels, so scale the gallery's fixed sizes to match GTK 3/4 and Qt. */
static int px(int size)
{
#if GTK_MAJOR_VERSION == 2
    int dpi = 0;
    g_object_get(gtk_settings_get_default(), "gtk-xft-dpi", &dpi, NULL);
    if (dpi >= 2 * 96 * 1024)
        return size * (dpi / (96 * 1024));
#endif
    return size;
}

static GtkWidget *box(GtkOrientation orientation)
{
#if GTK_MAJOR_VERSION >= 3
    return gtk_box_new(orientation, 8);
#else
    return orientation == GTK_ORIENTATION_HORIZONTAL
        ? gtk_hbox_new(FALSE, px(8)) : gtk_vbox_new(FALSE, px(8));
#endif
}

static void append(GtkWidget *box, GtkWidget *child, gboolean expand)
{
#if GTK_MAJOR_VERSION >= 4
    if (gtk_orientable_get_orientation(GTK_ORIENTABLE(box)) == GTK_ORIENTATION_VERTICAL)
        gtk_widget_set_vexpand(child, expand);
    else
        gtk_widget_set_hexpand(child, expand);
    gtk_box_append(GTK_BOX(box), child);
#else
    gtk_box_pack_start(GTK_BOX(box), child, expand, expand, 0);
#endif
}

static GtkWidget *row(GtkWidget *gallery, const char *caption)
{
    GtkWidget *line = box(GTK_ORIENTATION_HORIZONTAL);
    GtkWidget *label = gtk_label_new(caption);
#if GTK_MAJOR_VERSION >= 3
    gtk_label_set_xalign(GTK_LABEL(label), 0);
#else
    gtk_misc_set_alignment(GTK_MISC(label), 0, 0.5);
#endif
    gtk_widget_set_size_request(label, px(120), -1);
    append(line, label, FALSE);
    append(gallery, line, FALSE);
    return line;
}

static GtkWidget *entry(const char *text)
{
    GtkWidget *widget = gtk_entry_new();
#if GTK_MAJOR_VERSION >= 4
    gtk_editable_set_text(GTK_EDITABLE(widget), text);
#else
    gtk_entry_set_text(GTK_ENTRY(widget), text);
#endif
    return widget;
}

static GtkWidget *check(const char *label, gboolean active)
{
    GtkWidget *widget = gtk_check_button_new_with_label(label);
#if GTK_MAJOR_VERSION >= 4
    gtk_check_button_set_active(GTK_CHECK_BUTTON(widget), active);
#else
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(widget), active);
#endif
    return widget;
}

static GtkWidget *gallery_list(void)
{
#if GTK_MAJOR_VERSION >= 4
    GtkWidget *scroll = gtk_scrolled_window_new();
    GtkWidget *list = gtk_list_box_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), list);
#else
    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkWidget *list = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(list), FALSE);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(list), -1, NULL,
        gtk_cell_renderer_text_new(), "text", 0, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), list);
#endif
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),
        GTK_POLICY_NEVER, GTK_POLICY_ALWAYS);
#if GTK_MAJOR_VERSION >= 3
    gtk_scrolled_window_set_overlay_scrolling(GTK_SCROLLED_WINDOW(scroll), FALSE);
#endif
#if GTK_MAJOR_VERSION >= 4
    gtk_scrolled_window_set_has_frame(GTK_SCROLLED_WINDOW(scroll), TRUE);
#else
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(scroll), GTK_SHADOW_IN);
#endif
    gtk_widget_set_size_request(scroll, -1, px(140));

    for (int i = 1; i <= 24; ++i) {
        char text[16];
        g_snprintf(text, sizeof(text), "Item %02d", i);
#if GTK_MAJOR_VERSION >= 4
        GtkWidget *label = gtk_label_new(text);
        gtk_label_set_xalign(GTK_LABEL(label), 0);
        gtk_list_box_append(GTK_LIST_BOX(list), label);
        if (i == 2)
            gtk_list_box_select_row(GTK_LIST_BOX(list),
                gtk_list_box_get_row_at_index(GTK_LIST_BOX(list), i - 1));
#else
        GtkTreeIter iter;
        gtk_list_store_insert_with_values(store, &iter, -1, 0, text, -1);
        if (i == 2)
            gtk_tree_selection_select_iter(gtk_tree_view_get_selection(GTK_TREE_VIEW(list)), &iter);
#endif
    }
    return scroll;
}

static void populate(GtkWidget *window)
{
    GtkWidget *gallery = box(GTK_ORIENTATION_VERTICAL);
    char title[40];
    g_snprintf(title, sizeof(title), "Redmond2K Reference - GTK %d", GTK_MAJOR_VERSION);
    gtk_window_set_title(GTK_WINDOW(window), title);
    gtk_window_set_default_size(GTK_WINDOW(window), px(640), px(540));
#if GTK_MAJOR_VERSION >= 4
    gtk_widget_set_margin_top(gallery, 12);
    gtk_widget_set_margin_bottom(gallery, 12);
    gtk_widget_set_margin_start(gallery, 12);
    gtk_widget_set_margin_end(gallery, 12);
    gtk_window_set_child(GTK_WINDOW(window), gallery);
#else
    gtk_container_set_border_width(GTK_CONTAINER(window), px(12));
    gtk_container_add(GTK_CONTAINER(window), gallery);
#endif

    GtkWidget *line = row(gallery, "Buttons");
    GtkWidget *button = gtk_button_new_with_label("Enabled");
    append(line, button, FALSE);
    GtkWidget *disabled = gtk_button_new_with_label("Disabled");
    gtk_widget_set_sensitive(disabled, FALSE);
    append(line, disabled, FALSE);

    line = row(gallery, "Text fields");
    GtkWidget *text = entry("Editable");
    append(line, text, TRUE);
    disabled = entry("Disabled");
    gtk_widget_set_sensitive(disabled, FALSE);
    append(line, disabled, TRUE);

    line = row(gallery, "Check boxes");
    append(line, check("Checked", TRUE), FALSE);
    append(line, check("Unchecked", FALSE), FALSE);
    disabled = check("Disabled", TRUE);
    gtk_widget_set_sensitive(disabled, FALSE);
    append(line, disabled, FALSE);

#if GTK_MAJOR_VERSION >= 3
    line = row(gallery, "Switches");
    GtkWidget *on = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(on), TRUE);
    gtk_widget_set_valign(on, GTK_ALIGN_CENTER);
    append(line, on, FALSE);
    GtkWidget *off = gtk_switch_new();
    gtk_widget_set_valign(off, GTK_ALIGN_CENTER);
    append(line, off, FALSE);
    disabled = gtk_switch_new();
    gtk_widget_set_sensitive(disabled, FALSE);
    gtk_widget_set_valign(disabled, GTK_ALIGN_CENTER);
    append(line, disabled, FALSE);
#endif

    line = row(gallery, "Radio buttons");
#if GTK_MAJOR_VERSION >= 4
    GtkWidget *first = check("First", FALSE);
    GtkWidget *second = check("Second", FALSE);
    gtk_check_button_set_group(GTK_CHECK_BUTTON(second), GTK_CHECK_BUTTON(first));
    gtk_check_button_set_active(GTK_CHECK_BUTTON(first), TRUE);
#else
    GtkWidget *first = gtk_radio_button_new_with_label(NULL, "First");
    GtkWidget *second = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(first), "Second");
#endif
    append(line, first, FALSE);
    append(line, second, FALSE);

    line = row(gallery, "Drop-down");
    const char *choices[] = {"Choice A", "Choice B", "Choice C", NULL};
#if GTK_MAJOR_VERSION >= 4
    GtkWidget *choice = gtk_drop_down_new_from_strings(choices);
#else
    GtkWidget *choice = gtk_combo_box_text_new();
    for (int i = 0; choices[i] != NULL; ++i)
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(choice), choices[i]);
    gtk_combo_box_set_active(GTK_COMBO_BOX(choice), 0);
#endif
    append(line, choice, FALSE);

    line = row(gallery, "Progress (60%)");
    GtkWidget *progress = gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress), 0.6);
    append(line, progress, TRUE);
#if GTK_MAJOR_VERSION >= 3
    gtk_widget_set_valign(progress, GTK_ALIGN_CENTER);
#endif

    GtkWidget *tabs = gtk_notebook_new();
    gtk_notebook_append_page(GTK_NOTEBOOK(tabs), gallery_list(), gtk_label_new("List"));
    gtk_notebook_append_page(GTK_NOTEBOOK(tabs), gtk_label_new("Second tab"), gtk_label_new("Other"));
    append(gallery, tabs, TRUE);

#if GTK_MAJOR_VERSION < 4
    gtk_widget_show_all(gallery);
#endif
    gtk_window_set_focus(GTK_WINDOW(window), button);
}

#if GTK_MAJOR_VERSION >= 4
static void activate(GtkApplication *app, gpointer data)
{
    GtkWidget *window = gtk_application_window_new(app);
    (void)data;
    populate(window);
    gtk_window_present(GTK_WINDOW(window));
}
#endif

int main(int argc, char **argv)
{
#if GTK_MAJOR_VERSION >= 4
    GtkApplication *app = gtk_application_new("org.redmond2k.ReferenceGtk4", G_APPLICATION_NON_UNIQUE);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
#else
    gtk_init(&argc, &argv);
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    populate(window);
    gtk_widget_show(window);
    gtk_main();
    return 0;
#endif
}
