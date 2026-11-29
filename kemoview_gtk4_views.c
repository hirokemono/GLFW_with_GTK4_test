/***********************************************************************
 *  kemoview_gtk4_views.c
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on Oct, 20, 2026
 *  Copyright 2026 Dept. of Earth and Planetary Sciences,
 *  Inst. of Science Tokyo. All rights reserved.
 *
 ***********************************************************************/

#include "kemoview_gtk4_views.h"

struct kemoviewer_gtk_views * alloc_kemoviewer_gtk_views(struct kemoviewer_type *kemoviewer_data){
    struct kemoviewer_gtk_views *mbot;
    mbot = (struct kemoviewer_gtk_views *) malloc(sizeof(struct kemoviewer_gtk_views));
    if (mbot == NULL) {
        printf("malloc error for kemoviewer_gtk_views\n");
        exit(0);
    }
    
    mbot->psf_win_vws =    alloc_psf_gtk_window_view();
    mbot->fline_win_vws =  alloc_fline_gtk_window_view();
    mbot->tracer_win_vws = alloc_tracer_gtk_window_view();
    mbot->mesh_win_vws =   alloc_mesh_window_view();
    
    mbot->evo_gmenu = init_evoluaiton_menu_box(kemoviewer_data);
    mbot->view_menu = init_viewmat_widgets();
    mbot->rot_gmenu =   init_rotation_menu_box();
    mbot->quilt_gmenu = init_quilt_menu_box();
    mbot->pref_vws =    init_preference_view(kemoviewer_data);
    return mbot;
};

void dealloc_kemoviewer_gtk_views(struct kemoviewer_gtk_views *mbot){
    dealloc_psf_gtk_window(mbot->psf_win_vws);
    dealloc_fline_gtk_window(mbot->fline_win_vws);
    dealloc_tracer_gtk_window(mbot->tracer_win_vws);
    dealloc_mesh_window_view(mbot->mesh_win_vws);
    
    free(mbot->evo_gmenu);
    dealloc_preference_view(mbot->pref_vws);
    dealloc_rotation_gtk_menu(mbot->rot_gmenu);
    dealloc_viewmat_widgets(mbot->view_menu);
    
    free(mbot);
    return;
};

