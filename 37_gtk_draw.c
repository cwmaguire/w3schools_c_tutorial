#include <gtk/gtk.h>

/* - create a surface for the widget
 * - create a drawing context on that surface
 */

// off-screen buffer 
static cairo_surface_t *surface = NULL;

static void clear_surface(void){
  // drawing context
  cairo_t *cr;

  // This is clearing our off-screen image buffer surface
  cr = cairo_create(surface);

  // Use an RGB source to paint on our off-screen buffer surface;
  // the rgb is the source for the context andd the surface is the sink
  // RGB are doubles between 0 and 1; default is black; values are clamped to 1
  cairo_set_source_rgb(cr, 1, 1, 1); // white
  cairo_paint(cr);

  cairo_destroy(cr);
}

// Create a new surface on resize and destroy the old one
//
// Seems like we're guaranteed to have this run
//
// cb = "callback"
static void resize_cb(GtkWidget *widget, int width, int height, gpointer data){
  if(surface){
    cairo_surface_destroy(surface);
    surface = NULL;
  }

  // Wait, *if* the widget has a native surface?
  if(gtk_native_get_surface(gtk_widget_get_native(widget))){

    surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
                                         gtk_widget_get_width(widget),
                                         gtk_widget_get_height(widget));
    clear_surface();
  }
}

//static void draw_cb(GtkDrawingArea *drawing_area, cairo_t *cr, int width, int height, gpointer data){

// If you're not using a variable, just don't name it
// cb = "callback"
static void draw_cb(GtkDrawingArea *, cairo_t *cr, int width, int height, gpointer data){

  // cr is the *widget's* drawing context
  //
  // surface is *our* off-screen buffere

  // tell the compiler we're not using these; I still want to keep the name for my own reference
  (void)width;
  (void)height;
  (void)data;

  // I think Gtk sets up the context for our widget

  // set the source for what we should draw on the widget's context: we've
  // already used our own off-screen context to draw on the surface, now we're
  // telling the widget's context to use that as the source
  cairo_set_source_surface(cr, surface, 0, 0);
  cairo_paint(cr);
}

static void draw_brush(GtkWidget *widget, double x, double y){

  // Create a off-screen buffer drawing context backed by the off-screen cairo image surface 
  cairo_t *cr;
  cr = cairo_create(surface);
  cairo_rectangle(cr, x - 3, y - 3, 6, 6);
  cairo_fill(cr);
  cairo_destroy(cr);


  gtk_widget_queue_draw(widget);
}

// apparently these are stored in the "BSS" section because they are a part of
// the program, not the heap, but they aren't initialized. If they were
// initialized, they'd be in the "data" section.
static double start_x;
static double start_y;

static void drag_begin(GtkGestureDrag *gesture, double x, double y, GtkWidget *area){
  start_x = x;
  start_y = y;

  draw_brush(area, x, y);
}

static void drag_update(GtkGestureDrag *gesture, double x, double y, GtkWidget *area){
  draw_brush(area, start_x + x, start_y + y);
}

static void drag_end(GtkGestureDrag *gesture, double x, double y, GtkWidget *area){
  draw_brush(area, start_x + x, start_y + y);
}

static void pressed(GtkGestureClick *gesture, int n_press, double x, double y, GtkWidget *area){
  clear_surface();
  gtk_widget_queue_draw(area);
}

static void close_window(void){
  if(surface){
    cairo_surface_destroy(surface);
  }
}

static void activate(GtkApplication *app, gpointer user_data){
  GtkWidget *window;
  GtkWidget *frame;
  GtkWidget *drawing_area;
  GtkGesture *drag;
  GtkGesture *press;

  window = gtk_application_window_new(app);
  gtk_window_set_title(GTK_WINDOW(window), "Drawing Area");

  g_signal_connect(window, "destory", G_CALLBACK(close_window), NULL);

  frame = gtk_frame_new(NULL);
  gtk_window_set_child(GTK_WINDOW(window), frame);

  drawing_area = gtk_drawing_area_new();
  gtk_widget_set_size_request(drawing_area, 800, 600);
  gtk_frame_set_child(GTK_FRAME(frame), drawing_area);
  gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(drawing_area), draw_cb, NULL, NULL);
  g_signal_connect_after(drawing_area, "resize", G_CALLBACK(resize_cb), NULL);

  //draw_square(

  drag = gtk_gesture_drag_new();
  gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(drag), GDK_BUTTON_PRIMARY);
  gtk_widget_add_controller(drawing_area, GTK_EVENT_CONTROLLER(drag));
  g_signal_connect(drag, "drag-begin", G_CALLBACK(drag_begin), drawing_area);
  g_signal_connect(drag, "drag-update", G_CALLBACK(drag_update), drawing_area);
  g_signal_connect(drag, "drag-end", G_CALLBACK(drag_end), drawing_area);

  press = gtk_gesture_click_new();
  gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(press), GDK_BUTTON_SECONDARY);
  gtk_widget_add_controller(drawing_area, GTK_EVENT_CONTROLLER(press));

  g_signal_connect(press, "pressed", G_CALLBACK(pressed), drawing_area);

  gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv){
  GtkApplication *app;
  int status;

  app = gtk_application_new("org.gtk.example", G_APPLICATION_FLAGS_NONE);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);

  return status;
}
