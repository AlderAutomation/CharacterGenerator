#include <gtk/gtk.h>
#include <string.h>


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


static void gen_stats(AppWidgets *widgets) {
	int stat = g_random_int_range(8, 16); 
	char stat_text[12];
    snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->vitality_lbl, stat_text);

	stat = g_random_int_range(8, 16); 
	snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->strength_lbl, stat_text);

	stat = g_random_int_range(8, 16); 
	snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->agility_lbl, stat_text);

	stat = g_random_int_range(8, 16); 
	snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->charisma_lbl, stat_text);

	stat = g_random_int_range(8, 16); 
	snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->intelligence_lbl, stat_text);

	stat = g_random_int_range(8, 16); 
	snprintf(stat_text, sizeof(stat_text), "%d", stat);
    gtk_label_set_text(widgets->wisdom_lbl, stat_text);
}


static gboolean get_name_from_file(char *name, size_t size) {
	int randomName = g_random_int_range(1, 19947);

	FILE *readFilePtr = fopen("./names.txt", "r"); 

	if (readFilePtr == NULL) {
		printf("Failed to open file"); 
	
		return FALSE; 
	}

	for (int i = 0 ; i < randomName + 1 ; i ++ ) {
		fgets(name, size, readFilePtr); 

		if (i == randomName) {
			break;  
		}
	}

	fclose(readFilePtr); 

	return TRUE; 
}

// on click to auto generate name 
static void on_generate_name_clicked (GtkButton *button, gpointer data) {
	AppWidgets *widgets = data; 

	char player_name[200];   
	char greeting[220]; 

	if (!get_name_from_file(player_name, sizeof(player_name))) {
		return; 
	}

	// generate random character stats
	gen_stats(widgets); 

	snprintf(greeting, sizeof(greeting), "Hello, %s", player_name); 
	gtk_label_set_text(widgets->name_lbl, greeting); 
	gtk_widget_set_visible(GTK_WIDGET(widgets->name_lbl), TRUE); 
	gtk_widget_set_visible(GTK_WIDGET(widgets->stats_grid), TRUE); 
}


static void on_provided_name_clicked (GtkButton *button, gpointer data) {
	AppWidgets *widgets = data; 

	char player_name[200]; 
	char greeting[220]; 

	// logic for name entry 
	// placeholder name
	snprintf(player_name, sizeof(player_name), "Gary Replace"); 

	gen_stats(widgets); 

	snprintf(greeting, sizeof(greeting), "Hello, %s", player_name); 
	gtk_label_set_text(widgets->name_lbl, greeting); 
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
	// get needed layouts 
	widgets->stats_grid = GTK_GRID(gtk_builder_get_object(builder, "statsGrid"));

	// get needed buttons 
	widgets->gen_name_btn = GTK_BUTTON(gtk_builder_get_object(builder, "giveNameBtn")); 
	widgets->own_name_btn = GTK_BUTTON(gtk_builder_get_object(builder, "ownNameBtn")); 

	// get needed labels 
	widgets->name_lbl = GTK_LABEL(gtk_builder_get_object(builder, "nameLbl")); 
	widgets->vitality_lbl = GTK_LABEL(gtk_builder_get_object(builder, "vitalityLbl")); 
	widgets->strength_lbl = GTK_LABEL(gtk_builder_get_object(builder, "strengthLbl"));
	widgets->agility_lbl = GTK_LABEL(gtk_builder_get_object(builder, "agilityLbl"));
	widgets->charisma_lbl = GTK_LABEL(gtk_builder_get_object(builder, "charismaLbl"));
	widgets->intelligence_lbl = GTK_LABEL(gtk_builder_get_object(builder, "intelligenceLbl"));
	widgets->wisdom_lbl = GTK_LABEL(gtk_builder_get_object(builder, "wisdomLbl"));

	// set the window and app 
	gtk_window_set_application(window, app); 
	
	// signals 
    g_signal_connect(widgets->gen_name_btn, "clicked", G_CALLBACK(on_generate_name_clicked), widgets); 
	g_signal_connect(widgets->own_name_btn, "clicked", G_CALLBACK(on_provided_name_clicked), widgets); 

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
