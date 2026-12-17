#include <gtk/gtk.h>

typedef struct {
	// UI structures 
	GtkGrid *stats_grid; 

	// buttons 
	GtkButton *gen_name_btn; 
	GtkButton *own_name_btn; 
	GtkButton *save_btn; 
	GtkButton *redo_btn; 

	// output Labels
	GtkLabel *name_lbl; 
	GtkLabel *vitality_lbl; 
	GtkLabel *strength_lbl; 
	GtkLabel *agility_lbl; 
	GtkLabel *charisma_lbl; 
	GtkLabel *intelligence_lbl; 
	GtkLabel *wisdom_lbl; 

} AppWidgets; 


// on click to auto generate name 
static void on_generate_name_clicked (GtkButton *button, gpointer data) {
	AppWidgets *widgets = data; 

	gtk_label_set_text(widgets->name_lbl, "Hello, Billy"); 
	gtk_widget_set_visible(GTK_WIDGET(widgets->name_lbl), TRUE); 
	gtk_widget_set_visible(GTK_WIDGET(widgets->stats_grid), TRUE); 
}


// main window
static void activate(GtkApplication *app, gpointer data) {
	GtkBuilder *builder; 
	GtkWindow *window;

	AppWidgets *widgets = g_new0(AppWidgets, 1); 

	// UI Features 
	builder = gtk_builder_new_from_file("ui/character_generator.ui"); 
	window = GTK_WINDOW(gtk_builder_get_object(builder, "appWindow")); 
	widgets->stats_grid = GTK_GRID(gtk_builder_get_object(builder, "statsGrid"));
	widgets->gen_name_btn = GTK_BUTTON(gtk_builder_get_object(builder, "giveNameBtn")); 
	widgets->name_lbl = GTK_LABEL(gtk_builder_get_object(builder, "nameLbl")); 

	// set the window and app 
	gtk_window_set_application(window, app); 
	
	// signals 
    g_signal_connect(widgets->gen_name_btn, "clicked", G_CALLBACK(on_generate_name_clicked), widgets); 

	// show the window
	gtk_window_present(window); 

	// clean up the builder
	g_object_unref(builder); 

}


// main function 
int main (int argc, char **argv) {

	GtkApplication *app; 
	int status; 

	app = gtk_application_new("ca.alderautomation.charactergenerator", G_APPLICATION_DEFAULT_FLAGS); 

	g_signal_connect(app, "activate", G_CALLBACK(activate), NULL); 

	status = g_application_run(G_APPLICATION(app), argc, argv); 

	g_object_unref(app); 

	return status; 
}
