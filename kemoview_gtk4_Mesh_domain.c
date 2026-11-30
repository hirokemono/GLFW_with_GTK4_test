/***********************************************************************
 *  kemoview_gtk4_Mesh_domain.c
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on Oct, 20, 2026
 *  Copyright 2026 Dept. of Earth and Planetary Sciences,
 *  Inst. of Science Tokyo. All rights reserved.
 *
 ***********************************************************************/

#include "kemoview_gtk4_Mesh_domain.h"

static struct domain_gtk_menu * alloc_domain_menu(int iflag_group){
    struct domain_gtk_menu *domain_gmenu;
    domain_gmenu = (struct domain_gtk_menu *) malloc(sizeof(struct domain_gtk_menu));
    if (domain_gmenu == NULL) {
        printf("malloc error for domain_gtk_menu \n");
        exit(0);
    }
    domain_gmenu->iflag_group = iflag_group;
    return domain_gmenu;
};

static void set_domain_opacity_CB(GtkWidget *entry, gpointer user_data)
{
    struct kemoviewer_gl_type *kemo_gl
            = (struct kemoviewer_gl_type *) g_object_get_data(G_OBJECT(user_data), "kemoview_gl");
    int *iflag_group = (int *) g_object_get_data(G_OBJECT(user_data), "group_flag");
    
    float colorcode4[4];
    kemoview_get_mesh_color_code(kemo_gl->kemoview_data, *iflag_group,
                                 SURFSOLID_TOGGLE, colorcode4);
    colorcode4[3] = gtk_spin_button_get_value(GTK_SPIN_BUTTON(entry));
    
	kemoview_set_mesh_color_code(*iflag_group, SURFSOLID_TOGGLE,
                                 colorcode4, kemo_gl->kemoview_data);
    draw_full_gl(kemo_gl);
	return;
}

static GtkWidget * init_domain_opacity_box(struct kemoviewer_gl_type *kemo_gl,
                                           struct domain_gtk_menu *domain_gmenu){
    GtkEntryBuffer *entry_buf = gtk_entry_buffer_new("", -1);
    g_object_set_data(G_OBJECT(entry_buf), "kemoview_gl", (gpointer) kemo_gl);
    g_object_set_data(G_OBJECT(entry_buf), "group_flag",  (gpointer) &domain_gmenu->iflag_group);
    
    GtkAdjustment *adj_opacity2 = gtk_adjustment_new(1.0, 0.0, 1.0, 0.01, 0.01, 0.0);
    domain_gmenu->spin_patch_opacity = gtk_spin_button_new(GTK_ADJUSTMENT(adj_opacity2), 0, 2);
    g_signal_connect(G_OBJECT(domain_gmenu->spin_patch_opacity), "value-changed",
                     G_CALLBACK(set_domain_opacity_CB), G_OBJECT(entry_buf));
    
    GtkWidget *hbox_opacity = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_append(GTK_BOX(hbox_opacity), gtk_label_new("Patch opacity"));
    gtk_box_append(GTK_BOX(hbox_opacity), domain_gmenu->spin_patch_opacity);
    return hbox_opacity;
}

void set_gtk_domain_opacity(struct kemoviewer_gl_type *kemo_gl,
                            struct domain_gtk_menu *domain_gmenu){
    float color4[4];
    kemoview_get_mesh_color_code(kemo_gl->kemoview_data,
                                 domain_gmenu->iflag_group,
                                 SURFSOLID_TOGGLE, color4);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(domain_gmenu->spin_patch_opacity),
                              (double) color4[3]);
    return;
}

GtkWidget * init_draw_domain_scloolbox(struct kemoviewer_gl_type *kemo_gl,
                                       GtkWidget *window,
                                       struct domain_gtk_menu *domain_gmenu){
    domain_gmenu->draw_domain_vws = init_draw_mesh_list_box(kemo_gl, &domain_gmenu->iflag_group, window);
    domain_gmenu->all_domain_vws =  init_show_all_mesh_menu(kemo_gl, &domain_gmenu->iflag_group,
                                                            domain_gmenu->draw_domain_vws);
    
    GtkWidget *draw_domain_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_append(GTK_BOX(draw_domain_box), domain_gmenu->draw_domain_vws->sw3c_view_scroll);
    gtk_box_append(GTK_BOX(draw_domain_box), domain_gmenu->all_domain_vws->show_all_box);
    
    return wrap_into_scrollbox_gtk4(480, 320, draw_domain_box);
}

struct domain_gtk_menu * init_gtk_domain_menu(struct kemoviewer_gl_type *kemo_gl,
                                              int iflag_group, GtkWidget *window){
    struct domain_gtk_menu *domain_gmenu = alloc_domain_menu(iflag_group);
    
    GtkWidget *scrool_draw = init_draw_domain_scloolbox(kemo_gl, window, domain_gmenu);
    domain_gmenu->domain_patch_color_vws = init_mesh_color_menu_box(kemo_gl, "Patch color",
                                                                    &domain_gmenu->iflag_group,
                                                                    SURFSOLID_TOGGLE);
    domain_gmenu->domain_grid_color_vws =  init_mesh_color_menu_box(kemo_gl, "Grid color",
                                                                    &domain_gmenu->iflag_group,
                                                                    SURFGRID_TOGGLE);
    domain_gmenu->domain_node_color_vws =  init_mesh_color_menu_box(kemo_gl, "Node color",
                                                                    &domain_gmenu->iflag_group,
                                                                    SURFNOD_TOGGLE);
    GtkWidget *hbox_opacity = init_domain_opacity_box(kemo_gl, domain_gmenu);
    
    GtkWidget *domain_menu_grid = gtk_grid_new();
    gtk_grid_attach(GTK_GRID(domain_menu_grid), 
                    gtk_label_new("Patch color"),                             0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_patch_color_vws->color_sel_dropdown, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_patch_color_vws->color_pick_cell,    2, 0, 1, 1);
    
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    gtk_label_new("Grid color"),                              0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_grid_color_vws->color_sel_dropdown,  1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_grid_color_vws->color_pick_cell,     2, 1, 1, 1);
    
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    gtk_label_new("Node color"),                              0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_node_color_vws->color_sel_dropdown,  1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(domain_menu_grid),
                    domain_gmenu->domain_node_color_vws->color_pick_cell,     2, 2, 1, 1);
    
    GtkWidget *domain_menu_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_append(GTK_BOX(domain_menu_box), scrool_draw);
    gtk_box_append(GTK_BOX(domain_menu_box), hbox_opacity);
    gtk_box_append(GTK_BOX(domain_menu_box), domain_menu_grid);
    domain_gmenu->domain_menu_expander = wrap_into_scroll_expansion_gtk4("Subdomains", 360, 480,
                                                                         window, domain_menu_box);
    return domain_gmenu;
}

void set_gtk_domain_menu(struct kemoviewer_gl_type *kemo_gl,
                         struct domain_gtk_menu *domain_gmenu){
    set_mesh_color_menu(kemo_gl, domain_gmenu->iflag_group, domain_gmenu->domain_patch_color_vws);
    set_mesh_color_menu(kemo_gl, domain_gmenu->iflag_group, domain_gmenu->domain_grid_color_vws);
    set_mesh_color_menu(kemo_gl, domain_gmenu->iflag_group, domain_gmenu->domain_node_color_vws);
    
    set_gtk_domain_opacity(kemo_gl, domain_gmenu);
}

void dealloc_domain_menu(struct domain_gtk_menu *domain_gmenu){
    dealloc_show_all_mesh_menu(domain_gmenu->all_domain_vws);
    
    g_object_unref(domain_gmenu->spin_patch_opacity);
    dealloc_mesh_color_menu(domain_gmenu->domain_patch_color_vws);
    dealloc_mesh_color_menu(domain_gmenu->domain_grid_color_vws);
    dealloc_mesh_color_menu(domain_gmenu->domain_node_color_vws);
    dealloc_kemo_sw3c_columnview(domain_gmenu->draw_domain_vws);
    
    g_object_unref(domain_gmenu->domain_menu_expander);
    free(domain_gmenu);
    return;
};
