/***********************************************************************
 *  kemoview_gtk4_image_format_selector.h
 *  Kemoview_Cocoa
 *
 *  Created by Hiroaki Matsui on Oct, 20, 2026
 *  Copyright 2026 Dept. of Earth and Planetary Sciences,
 *  Inst. of Science Tokyo. All rights reserved.
 *
 ***********************************************************************/

#ifndef KEMOVIEW_GTK4_IMAGE_FORMAT_SELECTOR_
#define KEMOVIEW_GTK4_IMAGE_FORMAT_SELECTOR_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kemoviewer.h"
#include "kemoviewer_gl.h"

#include "calypso_GTK4.h"
#include "kemoview_gtk4_routines.h"

/*  prototypes */

GtkWidget * init_image_format_hbox(struct kemoviewer_gl_type *kemo_gl,
                                   int *id_image_format);
GtkWidget * init_movie_format_hbox(struct kemoviewer_gl_type *kemo_gl,
                                   int *id_image_format);
GtkWidget * init_movie_FPS_hbox(int *i_FPS);

#endif  /* KEMOVIEW_GTK4_IMAGE_FORMAT_SELECTOR_ */
