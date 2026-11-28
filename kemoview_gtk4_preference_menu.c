/***********************************************************************
 *  kemoview_gtk4_preference_menu.c
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on 12/03/04.
 *  Copyright 2012 Dept. of Earth and Planetary Science, UC Berkeley. All rights reserved.
 *
 ***********************************************************************/

#include "kemoview_gtk4_preference_menu.h"

struct preference_view * init_preference_view(struct kemoviewer_type *kemoviewer_data){
    struct preference_view *pref_vws
            = (struct preference_view *) malloc(sizeof(struct preference_view));
    if (pref_vws == NULL) {
        printf("malloc error for preference_view\n");
        exit(0);
    }
    
    pref_vws->id_def_format = SAVE_PNG;
    return pref_vws;
};


/*    Callbacks   */

static void set_background_CB(GObject    *object,
                              GParamSpec *pspec,
                              gpointer    user_data){
    GtkColorDialogButton *color_button = GTK_COLOR_DIALOG_BUTTON(object);
    struct kemoviewer_gl_type *kemo_gl
            = (struct kemoviewer_gl_type *) g_object_get_data(object, "kemoview_gl");
    
    const GdkRGBA *rgba = gtk_color_dialog_button_get_rgba(color_button);
    float color[4];
    set_RGB_from_GTK(rgba, color);
    kemoview_set_background_color(color, kemo_gl->kemoview_data);
//    printf("updated %f %f %f %f\n", color[0], color[1], color[2], color[3]);
    
    kemoview_gl_background_color(kemo_gl->kemoview_data);
    draw_fast_gl(kemo_gl);
    kemoview_gl_background_color(kemo_gl->kemoview_data);
    draw_full_gl(kemo_gl);
    
    return;
};

static GtkWidget * init_background_frame(struct kemoviewer_gl_type *kemo_gl){
    GtkWidget *hbox_bg_hbox;
    
    GdkRGBA bg_rgba;
    float color[4];
    kemoview_get_background_color(kemo_gl->kemoview_data, color);
    set_RGB_to_GTK(color, &bg_rgba);
    
    GtkColorDialog *color_dialog = gtk_color_dialog_new();
    gtk_color_dialog_set_title(color_dialog, "Choose a color");
    gtk_color_dialog_set_with_alpha (color_dialog, TRUE); // Allow transparency adjustments
    
    GtkWidget *color_button = gtk_color_dialog_button_new(color_dialog);
    gtk_color_dialog_button_set_rgba(GTK_COLOR_DIALOG_BUTTON(color_button), &bg_rgba);
    g_object_set_data(G_OBJECT(color_button), "kemoview_gl", (gpointer) kemo_gl);
    g_signal_connect(color_button, "notify::rgba", G_CALLBACK(set_background_CB), NULL);
    
    
    hbox_bg_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_append(GTK_BOX(hbox_bg_hbox), gtk_label_new("Background color: "));
    gtk_box_append(GTK_BOX(hbox_bg_hbox), color_button);
    
    return wrap_into_frame_gtk4("Background", hbox_bg_hbox);
}

static GtkWidget * init_image_format_frame(struct kemoviewer_gl_type *kemo_gl,
                                           int *id_def_format){
    GtkWidget *image_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *ImgFormat_hbox = init_image_format_hbox(kemo_gl, id_def_format);
    gtk_box_append(GTK_BOX(image_vbox), ImgFormat_hbox);
    return wrap_into_frame_gtk4("Image format", image_vbox);
}

static GtkWidget * init_preference_vbox(struct kemoviewer_gl_type *kemo_gl,
                                        struct preference_view *pref_vws,
                                        GtkWidget *window){
    GtkWidget *pref_vbox;
    
    pref_vws->shading_vws =       init_lighting_menu(kemo_gl, pref_vws->pref_window);
    GtkWidget *background_box =   init_background_frame(kemo_gl);
    pref_vws->shading_vws =       init_shading_mode_frame(kemo_gl);
    pref_vws->tube_menu_vws =     init_tube_pref_menu(kemo_gl);
    pref_vws->coastline_vws =     init_coastline_pref_menu(kemo_gl);
    pref_vws->axis_position_vws = init_axis_position_menu(kemo_gl);
    pref_vws->FPS_test_vws =      init_FPS_test_menu_frame(kemo_gl, window);
    pref_vws->num_threads_vws =   init_num_threads_menu(kemo_gl);
    GtkWidget *ImgFormat_frame =  init_image_format_frame(kemo_gl, &pref_vws->id_def_format);

    
    pref_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_append(GTK_BOX(pref_vbox), background_box);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->num_threads_vws->frame_NumThread);
    gtk_box_append(GTK_BOX(pref_vbox), ImgFormat_frame);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->lighting_vws->frame_lighting_menu);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->tube_menu_vws->frame_tube_pref);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->shading_vws->frame_shading_vws);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->coastline_vws->frame_coastline_pref);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->axis_position_vws->frame_spin_axis);
    gtk_box_append(GTK_BOX(pref_vbox), pref_vws->FPS_test_vws->frame_FPStest);
    return pref_vbox;
}

GtkWidget * init_preference_frame(struct kemoviewer_gl_type *kemo_gl,
                                  struct preference_view *pref_vws,
                                  GtkWidget *window){
    GtkWidget *frame_pref  = gtk_frame_new("Preferences");
    GtkWidget *pref_vbox = init_preference_vbox(kemo_gl, pref_vws, window);
	gtk_frame_set_child(GTK_FRAME(frame_pref), pref_vbox);
    return frame_pref;
}

GtkWidget * init_preference_scrollbox(struct kemoviewer_gl_type *kemo_gl,
                                      struct preference_view *pref_vws,
                                      GtkWidget *window){
    GtkWidget *scroll_pref;
    GtkWidget *pref_vbox = init_preference_vbox(kemo_gl, pref_vws, window);
    scroll_pref = wrap_into_scrollbox_gtk4(400, 400, pref_vbox);
    return scroll_pref;
}

GtkWidget * init_preference_expander(struct kemoviewer_gl_type *kemo_gl,
                                     struct preference_view *pref_vws,
                                     GtkWidget *window){
    GtkWidget *expander_pref;
    GtkWidget *pref_vbox = init_preference_vbox(kemo_gl, pref_vws, window);
    expander_pref = wrap_into_scroll_expansion_gtk4("Preferences", 480, 400,
                                                    window, pref_vbox);
    return expander_pref;
}

void set_preference_vbox(struct kemoviewer_gl_type *kemo_gl,
                         struct preference_view *pref_vws){
    set_lighting_menu(kemo_gl, pref_vws->lighting_vws);
    set_num_threads_menu(kemo_gl, pref_vws->num_threads_vws);
    set_FPS_test_menu(kemo_gl, pref_vws->FPS_test_vws);
    set_axis_position_menu(kemo_gl, pref_vws->axis_position_vws);
    set_shading_mode_view_frame(kemo_gl, pref_vws->shading_vws);
    set_tube_pref_menu(kemo_gl, pref_vws->tube_menu_vws);
    set_coastline_pref_menu(kemo_gl, pref_vws->coastline_vws);
    return;
};


void dealloc_preference_view(struct preference_view *pref_vws){
    dealloc_num_threads_menu(pref_vws->num_threads_vws);
    dealloc_FPS_test_menu(pref_vws->FPS_test_vws);
    dealloc_shading_mode_views(pref_vws->shading_vws);
    dealloc_axis_position_menu(pref_vws->axis_position_vws);
    dealloc_tube_pref_menu(pref_vws->tube_menu_vws);
    dealloc_coastline_pref_menu(pref_vws->coastline_vws);
    dealloc_lighting_menu(pref_vws->lighting_vws);
    free(pref_vws);
    return;
};
