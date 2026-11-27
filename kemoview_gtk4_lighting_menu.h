/***********************************************************************
 *  kemoview_gtk4_lighting_menu.h
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on Oct, 20, 2026
 *  Copyright 2026 Dept. of Earth and Planetary Sciences,
 *  Inst. of Science Tokyo. All rights reserved.
 *
 ***********************************************************************/

#ifndef KEMOVIEW_GTK4_LIGHTING_MENU_
#define KEMOVIEW_GTK4_LIGHTING_MENU_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kemoviewer_gl.h"
#include "m_kemoviewer_data.h"

#include "calypso_GTK4.h"
#include "columnview_real3_gtk4.h"
#include "columnview_light_positions.h"
#include "kemoview_gtk4_routines.h"

#include "view_modifier_glfw.h"

GtkWidget * init_lighting_frame(struct kemoviewer_gl_type *kemo_gl,
                                struct kemo_real3_columnview *light_vws,
                                GtkWidget *pref_window);

#endif /* KEMOVIEW_GTK4_LIGHTING_MENU_ */
