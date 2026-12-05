#include <gtk/gtk.h>

static void print_hello(GtkWidget *widget, gpointer data){
  printf("widget: %p\n", (void *)widget);
  printf("data: %p\n", data);
  g_print("Hello world\n");
}

static void activate(GtkApplication *app, gpointer user_data){
  printf("user_data: %p\n", user_data);

  GtkWidget *window;
  GtkWidget *button;
  GtkWidget *box;

  window = gtk_application_window_new(app);
  gtk_window_set_title(GTK_WINDOW(window), "Window");
  gtk_window_set_default_size(GTK_WINDOW(window), 800, 400);
  
  box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
  gtk_widget_set_valign(box, GTK_ALIGN_CENTER);

  gtk_window_set_child(GTK_WINDOW(window), box);

  button = gtk_button_new_with_label("Hello World");

  g_signal_connect(button, "clicked", G_CALLBACK(print_hello), NULL);

  // we're passing window as a "data" field that will be passed to the callback
  // "swapped" means we flip the widget and data params, so window is first ...
  // If you cast properly, C can ignore a 2nd param, so the 2nd swapped param, the widget we register the call on,
  // gets ignored.
  // For me, as a beginner, this is very tricky C, relying on pointer and int types sharing registers.
  // (In C, even if a value gets loaded in a register, your function doesn't have to use it reference it.)
  //
  // So, normal callback:
  //
  // static void my_callback(GtkWidget registered_widget, gpointer whatever_data_i_supplied)
  //
  // Swapped callback
  //
  // static void my_callback(gpointer whatever_data_i_supplied, GtkWidget registered_widget)
  //
  // I can actually cast a two-arg function to a one-arg function so that when my_callback/2 is called,
  // only the first argument is used in the function.
  g_signal_connect_swapped(button, "clicked", G_CALLBACK(gtk_window_destroy), window);

  gtk_box_append(GTK_BOX(box), button);
  gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv){

  GtkApplication *app;
  int status;

  app = gtk_application_new("org.maguire", G_APPLICATION_FLAGS_NONE);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);

  return status;

}
