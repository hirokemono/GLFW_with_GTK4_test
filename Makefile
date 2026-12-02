
SHELL = /bin/sh

SRCDIR = /Users/matsui/src_kemo
MAKEDIR = $(SRCDIR)/work

CC=mpicc

OPTFLAGS = -O3 -Wall -g
CPPFLAGS = -D__APPLE__ -DPNG_OUTPUT -DZLIB_IO -DGLFW3 -DFFMPEG
CPPFLAGS+= -DGL_SILENCE_DEPRECATION
CPPFLAGS+= -DGDK_DISABLE_DEPRECATED -DGTK_DISABLE_DEPRECATED

OPTFLAGS+= $(CPPFLAGS)

KEMO_INCLUDE= -I. -I$(GTK3_DIR) \
-I$(MAKEDIR)                    \
-I$(SRCDIR)/MHD/C_src/ZLIB_wrapper \
-I$(SRCDIR)/MHD/C_src/PNG_wrapper  \
-I$(SRCDIR)/MHD/C_src/CORE_C    \
-I$(SRCDIR)/MHD/C_src/CONTROLS  \
-I$(SRCDIR)/MHD/C_src/GLSL      \
-I$(SRCDIR)/MHD/C_src/KEMO_GL   \
-I/opt/homebrew/opt/zlib

KEMO_LIBS =     -L$(MAKEDIR) -lkemo_c
KEMO_LIB_FILES =  $(MAKEDIR)/libkemo_c.a 


PACKAGES = glfw3 libavutil libavcodec libavformat libswscale libpng

GTK4_CFLAGS = $(shell pkg-config --cflags gtk4 $(PACKAGES))
GTK4_LIBS =   $(shell pkg-config --libs gtk4 $(PACKAGES))

FRAMEWORKS = -framework OpenGL  -framework CoreVideo  -framework IOKit -framework Cocoa
FRAMEWORKS+= -L/opt/homebrew/opt/zlib/lib -lz


TARGET = kemoviewer_glfw_gtk4
SRC = \
kemoview_FFMPEG_encoder.c \
render_on_GLFW.c \
movie_from_GLFW_by_FFMPEG.c \
view_modifier_glfw.c \
\
calypso_GTK4.c \
columnview_real2_gtk4.c               \
columnview_real3_gtk4.c               \
columnview_sw1_chara_gtk4.c           \
columnview_sw3_chara_gtk4.c           \
columnview_colormap.c                 \
columnview_opacitymap.c               \
columnview_light_positions.c          \
columnview_draw_node.c                \
columnview_draw_mesh.c                \
exp_spin_buttons_gtk4.c               \
kemoview_cairo_colormap.c             \
kemoview_gtk4_routines.c              \
kemoview_gtk4_colorsel.c              \
kemoview_gtk4_colormode_menu.c        \
kemoview_gtk4_image_format_selector.c \
kemoview_gtk4_rotation_menu.c         \
kemoview_gtk4_rotation_expander.c     \
kemoview_gtk4_rotation_view.c         \
kemoview_gtk4_stereo_view.c           \
kemoview_gtk4_colormap_file_IO.c      \
kemoview_gtk4_viewmat_file_IO.c       \
kemoview_gtk4_texture_file_IO.c       \
kemoview_gtk4_viewmatrix_menu.c       \
kemoview_gtk4_viewmode_menu.c         \
kemoview_gtk4_field_selectors.c       \
kemoview_gtk4_range_menu.c            \
kemoview_gtk4_colorbar_switch.c       \
kemoview_gtk4_color_select.c          \
kemoview_gtk4_color_menu.c            \
kemoview_gtk4_isoline_color_sel.c     \
kemoview_gtk4_PSF_surf_color_sel.c    \
kemoview_gtk4_PSF_surface_menu.c      \
kemoview_gtk4_PSF_isoline_switch.c    \
kemoview_gtk4_PSF_isoline_params.c    \
kemoview_gtk4_PSF_isoline_menu.c      \
kemoview_gtk4_PSF_vec_mode_sel.c      \
kemoview_gtk4_PSF_vec_color_sel.c     \
kemoview_gtk4_PSF_vec_param_menu.c    \
kemoview_gtk4_PSF_vector_menu.c       \
kemoview_gtk4_PSF_menu.c              \
kemoview_gtk4_PSF_selectors.c         \
kemoview_gtk4_PSF_window.c            \
kemoview_gtk4_Fline_thickness.c       \
kemoview_gtk4_Fline_menu.c            \
kemoview_gtk4_Fline_window.c          \
kemoview_gtk4_Tracer_ref_vector.c     \
kemoview_gtk4_Tracer_increment.c      \
kemoview_gtk4_Tracer_menu.c           \
kemoview_gtk4_Tracer_window.c         \
kemoview_gtk4_Mesh_color_menu.c       \
kemoview_gtk4_Mesh_color_sel.c        \
kemoview_gtk4_Mesh_polygon_sel.c      \
kemoview_gtk4_Mesh_draw_all.c         \
kemoview_gtk4_Mesh_groups_menu.c      \
kemoview_gtk4_Node_draw_all.c         \
kemoview_gtk4_Node_group_menu.c       \
kemoview_gtk4_Mesh_menu.c             \
kemoview_gtk4_Mesh_window.c           \
kemoview_gtk4_evo_step_menu.c         \
kemoview_gtk4_evolution_menu.c        \
kemoview_gtk4_quilt_menu.c            \
kemoview_gtk4_lighting_menu.c         \
kemoview_gtk4_side_selector.c         \
kemoview_gtk4_shading_selector.c      \
kemoview_gtk4_shading_mode_menu.c     \
kemoview_gtk4_tube_pref_menu.c        \
kemoview_gtk4_axis_posi_sel.c         \
kemoview_gtk4_coast_prefs_menu.c      \
kemoview_gtk4_axis_prefs_menu.c       \
kemoview_gtk4_performance_menu.c      \
kemoview_gtk4_preference_menu.c       \
kemoview_gtk4_pref_window.c           \
kemoview_gtk4_menu_button.c           \
kemoview_gtk4_axis_menu.c             \
kemoview_gtk4_views.c                 \
kemoview_gtk4_fileselector.c          \
kemoview_gtk4_main_menu.c             \
\
kemo_mesh_viewer_glfw_gtk4.c          \
main_kemoviewer_glfw_gtk4.c

SRC_CV3 = \
calypso_GTK4.c \
columnview/columnview_test_3.c

SRC_CV5 = \
calypso_GTK4.c \
columnview/columnview_test_5.c

SRC_CV6 = \
calypso_GTK4.c \
columnview/columnview_test_6.c

SRC_CV7 = \
calypso_GTK4.c \
columnview/columnview_test_7.c

SRC_CV10 = \
calypso_GTK4.c \
columnview/columnview_test_10.c

SRC_CV11 = \
calypso_GTK4.c \
columnview/columnview_test_11.c

SRC_CV12 = \
calypso_GTK4.c \
columnview/columnview_test_12.c

SRC_CV13 = \
columnview/columnview_test_13.c

SRC_CV14 = \
columnview/columnview_test.c    \
columnview/columnview_test_14.c


OBJS = \
$(MAKEDIR)/kemoviewer_gl.o

all: $(TARGET)

$(KEMO_LIB_FILES): 
	cd $(MAKEDIR); make $(KEMO_LIB_FILES)

$(TARGET): $(SRC) $(OBJS) $(KEMO_LIB_FILES)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

menu_test: menutest/menu_test.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

color_dialog_test: color_dialog/color_dialog_test.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_1: columnview/columnview_test_1.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_2: columnview/columnview_test_2.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_3: $(SRC_CV3)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV3) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_4: columnview/columnview_test_4.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_5: $(SRC_CV5)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV5) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_6: $(SRC_CV6)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV6) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_7: $(SRC_CV7)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV7) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_8: columnview/columnview_test_8.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_9: columnview/columnview_test_9.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $< \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_10: $(SRC_CV10)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV10) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_11: $(SRC_CV11)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV11) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_12: $(SRC_CV12)
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV12) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_13: $(SRC_CV13) columnview/columnview_test.h
	$(CC) -Icolumnview $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV13) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

columnview_test_14: $(SRC_CV14) columnview/columnview_test.h
	$(CC) -Icolumnview $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -o $@ $(SRC_CV14) \
	$(OBJS) $(KEMO_LIBS)  $(GTK4_LIBS) $(FRAMEWORKS)

%.o: %.c
	$(CC) $(OPTFLAGS) $(GTK4_CFLAGS) $(KEMO_INCLUDE) -c $<

clean:
	rm -rf *.o *.mod *~
	rm -rf menu_test*
	rm -rf color_dialog_test*
	rm -rf columnview_test_*
	for target in $(TARGET); do \
		(rm -fr $${target}*) \
	done; \
