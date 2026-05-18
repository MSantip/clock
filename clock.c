#include <gtk/gtk.h>
#include <cairo.h>
#include <time.h>
#include <math.h>

GtkWidget *draw;

#define PI 3.141

double win_size_x = 800;
double win_size_y = 800;
double time_pos_x = 400;
double time_pos_y = 400;
double def_r = 150;

void s_m_h(cairo_t *cr, double a, double len) {
    cairo_set_source_rgb(cr, 0, 0, 0);
    double end_x = time_pos_x + len * sin(a);
    double end_y = time_pos_y - len * cos(a);
    cairo_set_line_width(cr, 2);
    cairo_move_to(cr, time_pos_x, time_pos_y);
    cairo_line_to(cr, end_x, end_y);
    cairo_stroke(cr);
}

gboolean frame(GtkWidget *self, cairo_t *cr, gpointer data) {
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);

    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_arc(cr, time_pos_x, time_pos_y, def_r, 0, 2 * PI);
    cairo_stroke(cr);
    for(int i = 0; i < 60; i++) {
        double a = (i / 60.0) * 2 * PI;
        double start_x = time_pos_x + (def_r - 10) * sin(a);
        double start_y = time_pos_y - (def_r - 10) * cos(a);
        double end_x = time_pos_x + def_r * sin(a);
        double end_y = time_pos_y - def_r * cos(a);
        cairo_move_to(cr, start_x, start_y);
        cairo_line_to(cr, end_x, end_y);
        if (i % 5 == 0) {
            cairo_set_line_width(cr, 4);
        }
        else {
            cairo_set_line_width(cr, 2);
        }
        cairo_stroke(cr);
    }
    for(int i = 1; i <= 12; i++) {
        char lst[3];
        sprintf(lst, "%d", i);
        double b = (i / 12.0) * 2 * PI;
        double num_pos_x = time_pos_x + (def_r - 30) * sin(b);
        double num_pos_y = time_pos_y - (def_r - 30) * cos(b);
        cairo_text_extents_t txt;
        cairo_select_font_face(cr, "Arial", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 20);
        cairo_text_extents(cr, lst, &txt);
        cairo_move_to(cr, num_pos_x - txt.width / 2, num_pos_y + txt.height / 2);
        cairo_show_text(cr, lst);
    }
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    double s = (*lt).tm_sec;
    double m = (*lt).tm_min + s / 60.0;
    double h = ((*lt).tm_hour % 12) + m / 60.0;
    s_m_h(cr, s * 2 * PI / 60, def_r * 0.9);
    s_m_h(cr, m * 2 * PI / 60, def_r * 0.7);
    s_m_h(cr, h * 2 * PI / 12, def_r * 0.5);
    cairo_fill(cr);
    return FALSE;
}

gboolean tik(gpointer data) {
    gtk_widget_queue_draw(draw);
    return TRUE;
}

gboolean buttons(GtkWidget *self, GdkEventKey *event, gpointer data) {
    switch ((*event).keyval)
    {
        case GDK_KEY_plus:
        case GDK_KEY_equal:
        case GDK_KEY_KP_Add:
            if ((win_size_x / 2 - fabs(win_size_x / 2 - time_pos_x) > def_r) && (win_size_y / 2 - fabs(win_size_y / 2 - time_pos_y) > def_r)) {
                def_r += 10;
            }
            break;
        case GDK_KEY_minus:
        case GDK_KEY_KP_Subtract:
            if (def_r > 100) {
                def_r -= 10;
            }
            break;
        case GDK_KEY_Left:
            if (time_pos_x - def_r > 0) {
                time_pos_x -= 10;
            }
            break;
        case GDK_KEY_Right:
            if (def_r + time_pos_x - win_size_x / 2 < win_size_x / 2) {
                time_pos_x += 10;
            }
            break;
        case GDK_KEY_Down:
            if (def_r + time_pos_y - win_size_y / 2 < win_size_y / 2) {
                time_pos_y += 10;
            }
            break;
        case GDK_KEY_Up:
            if (time_pos_y - def_r > 0) {
                time_pos_y -= 10;
            }
            break;
    }
    gtk_widget_queue_draw(draw);
    return TRUE;
}

int main(int argc, char *argv[]) {
    GtkWidget *win;
    gtk_init(&argc, &argv);
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "");
    gtk_window_set_default_size(GTK_WINDOW(win), win_size_x, win_size_y);

    draw = gtk_drawing_area_new();
    gtk_container_add(GTK_CONTAINER(win), draw);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(draw, "draw", G_CALLBACK(frame), NULL);
    g_signal_connect(win, "key-press-event", G_CALLBACK(buttons), NULL);

    g_timeout_add(1000, tik, NULL);
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
