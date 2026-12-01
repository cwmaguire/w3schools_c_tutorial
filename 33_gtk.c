#include <gtk/gtk.h>

static void activate (GtkApplication *app, gpointer user_data){
  GtkWidget *window;

  printf("user_data: %p\n", user_data);

  // GTK_WINDOW seems to be a complicated type check macro
  // that uses Glib type checking

  window = gtk_application_window_new(app);
  gtk_window_set_title(GTK_WINDOW(window), "Window");
  gtk_window_set_default_size(GTK_WINDOW(window), 200, 200);
  gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv){

  // providing command line arguments gets a CRITICAL ... error? from Glib
  // "This application can not open files."
  for(int i = 0; i < argc; i++){
    printf("arg %i: %s\n", i, argv[i]);
  }

  GtkApplication *app;
  int status;

  app = gtk_application_new("org.gtk.example", G_APPLICATION_FLAGS_NONE);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);

  return status;
}
