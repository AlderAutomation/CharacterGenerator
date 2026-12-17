#include <gtk/gtk.h>


static void activate(GtkApplication *app, gpointer data) {
	GtkBuilder *builder; 
	GtkWindow *window; 

	builder = gtk_builder_new_from_file("ui/character_generator.ui"); 

	window = GTK_WINDOW(gtk_builder_get_object(builder, "appWindow")); 

	gtk_window_set_application(window, app); 

	gtk_window_present(window); 
	
	g_object_unref(builder); 

}


int main (int argc, char **argv) {

	GtkApplication *app; 
	int status; 

	app = gtk_application_new("ca.alderautomation.charactergenerator", G_APPLICATION_DEFAULT_FLAGS); 

	g_signal_connect(app, "activate", G_CALLBACK(activate), NULL); 

	status = g_application_run(G_APPLICATION(app), argc, argv); 

	return 0; 
}
