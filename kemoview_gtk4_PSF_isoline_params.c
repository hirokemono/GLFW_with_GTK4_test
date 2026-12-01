/***********************************************************************
 *  kemoview_gtk4_PSF_isoline_params.c
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on Oct, 20, 2026
 *  Copyright 2026 Dept. of Earth and Planetary Sciences,
 *  Inst. of Science Tokyo. All rights reserved.
 *
 ***********************************************************************/

#include "kemoview_gtk4_PSF_isoline_params.h"

static struct psf_isoline_param_menu * alloc_psf_isoline_param_menu(void){
    struct psf_isoline_param_menu *isoline_param_vws;
	isoline_param_vws = (struct psf_isoline_param_menu *) malloc(sizeof(struct psf_isoline_param_menu));
    if(isoline_param_vws == NULL){
        printf("malloc error for psf_isoline_param_menu\n");
        exit(0);
    }
    return isoline_param_vws;
};

static void set_nline_CB(GtkWidget *entry, gpointer user_data)
{
    struct kemoviewer_gl_type *kemo_gl = ( struct kemoviewer_gl_type *) user_data;
	int gtk_intvalue = (int) gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(entry));
	kemoview_set_PSF_color_param(ISET_NLINE, gtk_intvalue, kemo_gl->kemoview_data);
	
    draw_full_gl(kemo_gl);
	return;
}

static void set_width_CB(GtkWidget *entry, gpointer user_data)
{
	double current_width;
	int i_digit;
    struct kemoviewer_gl_type *kemo_gl = (struct kemoviewer_gl_type *) user_data;
	double gtk_value = gtk_spin_button_get_value(GTK_SPIN_BUTTON(entry));
    kemoview_get_VIZ_color_w_exp(kemo_gl->kemoview_data,
                                 SURFACE_RENDERING, ISET_WIDTH,
                                 &current_width, &i_digit);
    kemoview_set_VIZ_color_value_w_exp(SURFACE_RENDERING, ISET_WIDTH,
                                       gtk_value, i_digit,
                                       kemo_gl->kemoview_data);
	
    draw_full_gl(kemo_gl);
	return;
}

static void set_digit_CB(GtkWidget *entry, gpointer user_data)
{
	double current_width;
	int i_digit;
    struct kemoviewer_gl_type *kemo_gl = (struct kemoviewer_gl_type *) user_data;
	int gtk_value = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(entry));
    kemoview_get_VIZ_color_w_exp(kemo_gl->kemoview_data,
                                 SURFACE_RENDERING, ISET_WIDTH,
                                 &current_width, &i_digit);
    kemoview_set_VIZ_color_value_w_exp(SURFACE_RENDERING, ISET_WIDTH,
                                       current_width, gtk_value,
                                       kemo_gl->kemoview_data);
	
    draw_full_gl(kemo_gl);
	return;
}

struct psf_isoline_param_menu * init_isoline_line_params(struct kemoviewer_gl_type *kemo_gl){
    struct psf_isoline_param_menu *isoline_param_vws = alloc_psf_isoline_param_menu();
    
    GtkAdjustment *adj_nline = gtk_adjustment_new (10, 0, 200, 1, 1, 0.0);
	isoline_param_vws->spin_nline = gtk_spin_button_new(GTK_ADJUSTMENT(adj_nline), 0, 0);
	g_signal_connect(isoline_param_vws->spin_nline, "value-changed",
                     G_CALLBACK(set_nline_CB), (gpointer) kemo_gl);
	
	GtkAdjustment *adj_width = gtk_adjustment_new(1, 0, 9, 1, 1, 0);
	isoline_param_vws->spin_width = gtk_spin_button_new(GTK_ADJUSTMENT(adj_width), 0, 0);
	g_signal_connect(isoline_param_vws->spin_width, "value-changed", 
                     G_CALLBACK(set_width_CB), (gpointer) kemo_gl);
	
	GtkAdjustment *adj_digit = gtk_adjustment_new(0, -10, 10, 1, 1, 0);
	isoline_param_vws->spin_digit = gtk_spin_button_new(GTK_ADJUSTMENT(adj_digit), 0, 0);
	g_signal_connect(isoline_param_vws->spin_digit, "value-changed",
                     G_CALLBACK(set_digit_CB), (gpointer) kemo_gl);
    
    isoline_param_vws->hbox_nline = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
	gtk_box_append(GTK_BOX(isoline_param_vws->hbox_nline), gtk_label_new("Num. of lines: "));
	gtk_box_append(GTK_BOX(isoline_param_vws->hbox_nline), isoline_param_vws->spin_nline);
	
	isoline_param_vws->hbox_width = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
	gtk_box_append(GTK_BOX(isoline_param_vws->hbox_width), gtk_label_new("Line Width: "));
	gtk_box_append(GTK_BOX(isoline_param_vws->hbox_width), isoline_param_vws->spin_width);
	gtk_box_append(GTK_BOX(isoline_param_vws->hbox_width), gtk_label_new("X 10^"));
    gtk_box_append(GTK_BOX(isoline_param_vws->hbox_width), isoline_param_vws->spin_digit);
    
    return isoline_param_vws;
}

void set_gtk_isoline_params_menu(struct kemoviewer_gl_type *kemo_gl,
                                 struct psf_isoline_param_menu *isoline_param_vws){
    double current_width;
    int i_digit;
    int current_nline = kemoview_get_PSF_color_param(kemo_gl->kemoview_data, ISET_NLINE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(isoline_param_vws->spin_nline), (double) current_nline);
    
    kemoview_get_VIZ_color_w_exp(kemo_gl->kemoview_data,
                                 SURFACE_RENDERING, ISET_WIDTH,
                                 &current_width, &i_digit);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(isoline_param_vws->spin_width), current_width);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(isoline_param_vws->spin_digit), (double) i_digit);
    return;
};

void dealloc_psf_isoline_param_menu(struct psf_isoline_param_menu *isoline_param_vws){
    g_object_unref(isoline_param_vws->spin_nline);
    g_object_unref(isoline_param_vws->spin_width);
    g_object_unref(isoline_param_vws->spin_digit);
    g_object_unref(isoline_param_vws->hbox_nline);
    g_object_unref(isoline_param_vws->hbox_width);
    free(isoline_param_vws);
    return;
};
