/* High-level GUI API wrappers.
 *
 * These functions hide the pdgui_vmess format strings behind
 * descriptive names so GUI calls can be migrated without touching
 * Tcl/Tk message formatting at each call site.
 */

#ifndef G_API_H
#define G_API_H

#include "m_pd.h"
#include "g_canvas.h"

// define
struct pdgui_ctx {
    char *libdir;
};

/* Starts and ends */
typedef struct pdgui_ctx pdgui_ctx;
pdgui_ctx *pdgui_newctx(void);

/* init */
int pdgui_init(pdgui_ctx *ctx);

/* text editor / text window helpers */
void pdgui_textwindow_clear(void *owner);
void pdgui_textwindow_append(void *owner, const char *text_utf8);
void pdgui_textwindow_append_atoms(void *owner, int argc, t_atom *argv);
void pdgui_textwindow_set_dirty(void *owner, int dirty);
void pdgui_textwindow_open(void *owner, const char *geometry, const char *title, int fontsize);
void pdgui_textwindow_close(void *owner);
void pdgui_textwindow_deiconify(void *owner);
void pdgui_textwindow_raise(void *owner);
void pdgui_textwindow_focus_widget(const char *widget_path);
void pdgui_textwindow_destroy(void *owner);
void pdgui_window_focus(t_canvas *canvas);

/* toplevel window helpers */
void pdgui_window_destroy(const char *window_id);
void pdgui_canvas_destroy(t_canvas *canvas);

/* canvas drawing helpers */
void pdgui_canvas_coords4(t_canvas *c, const char *tag, int x1, int y1, int x2, int y2);
void pdgui_canvas_coords2(t_canvas *c, const char *tag, int x, int y);
void pdgui_canvas_itemconfigure_int(t_canvas *c, const char *tag, const char *option, int value);
void pdgui_canvas_itemconfigure_color(t_canvas *c, const char *tag, const char *option, int color);
void pdgui_canvas_itemconfigure_font_and_color(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms, const char *color_option, int color);
void pdgui_canvas_itemconfigure_font(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms);
void pdgui_canvas_create_rectangle(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags);
void pdgui_canvas_create_rectangle_filled_outline(t_canvas *c, int x1, int y1, int x2, int y2, int fill, int outline, int ntags, char **tags);
void pdgui_canvas_create_oval(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags);
void pdgui_canvas_create_text(t_canvas *c, int x, int y, const char *anchor, int ntags, char **tags);
void pdgui_canvas_delete(t_canvas *c, const char *tag);
void pdgui_canvas_move(t_canvas *c, const char *tag, int dx, int dy);
void pdgui_canvas_lower(t_canvas *c, const char *tag, const char *below);
void pdgui_canvas_raise(t_canvas *c, const char *tag, const char *above);

/* dialogs / configuration */
void pdgui_dialog_audio_set_configuration(int ndevI, const char **devicesI, int nusedI, const t_float *usedI, int nchI, const t_float *chI,
	int ndevO, const char **devicesO, int nusedO, const t_float *usedO, int nchO, const t_float *chO,
	const char *srate, const char *blocksize, int advance, const char *callback, int canmulti);
void pdgui_dialog_audio_refresh_ui(void);
void pdgui_dialog_midi_set_configuration(int api, int ndevI, const char **devicesI, int nusedI, const t_float *usedI,
	int ndevO, const char **devicesO, int nusedO, const t_float *usedO);
void pdgui_plugin_dispatch(int argc, t_atom *argv);
void pdgui_menus_update_window_menu(void);
void pdgui_canvas_reflecttitle(t_canvas *x, const char *dir, const char *name, const char *suffix, int dirty);
void pdgui_canvas_create_line(t_canvas *c, int x1, int y1, int x2, int y2, int width, int color, int ntags, char **tags);
void pdgui_canvas_create_line_width(t_canvas *c, int x1, int y1, int x2, int y2, int width, int ntags, char **tags);
void pdgui_canvas_create_line_basic(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags);
void pdgui_canvas_create_line_fill(t_canvas *c, int x1, int y1, int x2, int y2, int color, int ntags, char **tags);
void pdgui_canvas_create_line_gop(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int color, int width, const char *capstyle, const char *tag);
void pdgui_canvas_delete_all(t_canvas *c);
void pdgui_canvas_getscroll(t_canvas *c);
void pdgui_pdwindow_busyrelease(void);
void pdgui_undomenu(t_canvas *c, const char *undo_action, const char *redo_action);
void pdgui_canvas_create_polygon_opts(t_canvas *c, int width, int fill, int outline, int smooth, int ntags, char **tags);
void pdgui_canvas_create_line_smooth(t_canvas *c, int x1, int y1, int x2, int y2, double width, int color, int smooth, int ntags, char **tags);
void pdgui_canvas_create_rectangle_full(t_canvas *c, int x1, int y1, int x2, int y2, int fill, double width, int ntags, char **tags);
void pdgui_canvas_create_polygon_rect(t_canvas *c, int x1, int y1, int x2, int y2, int width, const char *fill, const char *joinstyle, int ntags, char **tags);
void pdgui_canvas_create_line_poly(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, const char *capstyle, int color, int ntags, char **tags);
void pdgui_canvas_create_line_poly_tag(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, int color, const char *tag);
void pdgui_canvas_create_line_coords_cap(t_canvas *c, int ncoords, const int *coords, int width, int color, const char *capstyle, int ntags, char **tags);
void pdgui_canvas_create_rectangle_tag(t_canvas *c, int x1, int y1, int x2, int y2, const char *tag);
void pdgui_canvas_create_polygon_tags(t_canvas *c, int x, int y, int ntags, char **tags);
void pdgui_canvas_coords_floatwords(t_canvas *c, const char *tag, int npoints2, t_float *coords);
void pdgui_canvas_coords_intlist(t_canvas *c, const char *tag, int ncoords, const int *coords);
void pdgui_canvas_itemconfigure_fill_outline(t_canvas *c, const char *tag, int fill, int outline);
void pdgui_canvas_itemconfigure_fill(t_canvas *c, const char *tag, int fill);
void pdgui_canvas_itemconfigure_width_fill(t_canvas *c, const char *tag, int width, int fill);
void pdgui_canvas_itemconfigure_width_fill_outline(t_canvas *c, const char *tag, int width, int fill, int outline);
void pdgui_canvas_itemconfigure_text_font_color(t_canvas *c, const char *tag, const char *text, int natoms, t_atom *fontatoms, int color);
void pdgui_canvas_itemconfigure_fill_text(t_canvas *c, const char *tag, int fill, const char *text);
void pdgui_canvas_itemconfigure_text(t_canvas *c, const char *tag, const char *text);
void pdgui_canvas_create_text_full(t_canvas *c, int x, int y, const char *anchor, int fill, const char *text, int natoms, t_atom *fontatoms, int ntags, char **tags);
void pdgui_canvas_itemconfigure_width(t_canvas *c, const char *tag, int width);
void pdgui_canvas_itemconfigure_dash(t_canvas *c, const char *tag, const char *dashspec);
void pdgui_canvas_create_line_dashed(t_canvas *c, int ncoords, const int *coords, double width, int color, const char *capstyle, const char *dashspec, int ntags, char **tags);
void pdgui_canvas_raise_tag(t_canvas *c, const char *tag);
void pdgui_text_new(t_canvas *c, int ntags, char **tags, int x, int y, const char *text, int fontsize, int color);
void pdgui_text_new_dbl(t_canvas *c, int ntags, char **tags, double x, double y, const char *text, int fontsize, int color);
void pdgui_text_set(t_canvas *c, const char *tag, const char *text);
void pdgui_text_select_from(t_canvas *c, const char *tag, int index);
void pdgui_text_select_to(t_canvas *c, const char *tag, int index);
void pdgui_text_select_clear(t_canvas *c);
void pdgui_text_focus(t_canvas *c, const char *tag);
void pdgui_text_focus_none(t_canvas *c);
void pdgui_text_icursor(t_canvas *c, const char *tag, int index);
void pdgui_text_editing(t_canvas *c, const char *tag, int on);
void pdgui_pd_audio_state(int on);
void pdgui_pdwindow_add_missingobject(void *owner, const char *symname);
void pdgui_dialog_preferences_create(void);
void pdgui_canvas_raise_window(t_canvas *canvas);
void pdgui_canvas_new(t_canvas *canvas, int width, int height, const char *winpos, int edit);
void pdgui_canvas_new_color(t_canvas *canvas, int width, int height, const char *winpos, int edit, int bgcolor, int fgcolor);
void pdgui_canvas_setparents(t_canvas *canvas, unsigned int nparents, t_canvas **parents);
void pdgui_canvas_menuclose(t_canvas *canvas, t_symbol *winsym, int natoms, t_atom *atoms);
void pdgui_canvas_popup(t_canvas *canvas, int xpos, int ypos, int canprop, int canopen);
void pdgui_canvas_cords_to_foreground(t_canvas *canvas, int on);
void pdgui_canvas_configure_cursor(t_canvas *canvas, const char *cursor);
void pdgui_canvas_postscript_file(t_canvas *canvas, const char *filename);
void pdgui_canvas_showfindresult(t_canvas *canvas, int found, int findindex, int myindex);
void pdgui_canvas_setmouse(t_canvas *canvas, int hotspot, int ypos);
void pdgui_canvas_saveas(t_canvas *canvas, const char *name, const char *dir, int destroy);
void pdgui_openpanel(const char *label, const char *path, int mode, t_canvas *canvas);
void pdgui_savepanel(const char *label, const char *path, t_canvas *canvas);
void pdgui_menu_openfile(const char *path);
void pdgui_array_listview_setpage(const char *name, int page, int maxpage, int pagesize);
void pdgui_array_listview_setdata(const char *name, int offset, int length, void *data);
void pdgui_array_listview_focus(const char *name, int top_item);
void pdgui_array_listview_close(const char *name);
void pdgui_array_listview_fillpage(const char *name);
void pdgui_dialog_path_set_paths(unsigned int nsearch, const char **search, unsigned int ntemp, const char **temp,
	unsigned int nstatic, const char **staticpath);
void pdgui_dialog_startup_set_libraries(unsigned int nlibs, const char **libs);
void pdgui_dialog_startup_set_flags(const char *flags);
void pdgui_update_audio_api(int api);
void pdgui_update_midi_api(int api);
void pdgui_update_dsp_state(int on);
void pdgui_update_dio_state(int on);
void pdgui_ping_watchdog(void);
void pdgui_ping(void);
void pdgui_deken_set_platform(const char *os, const char *cpu, double ptrsize_bits, double float_bits);
void pdgui_dialog_canvas_set_text(const char *text);
void pdgui_pd_texteditor(int size, const char *buf);
void pdgui_gui_raise(void *owner, const char *what);
void pdgui_gui_lower(void *owner, const char *what);
void pdgui_check_canvas(t_canvas *canvas, unsigned int nmsg, const char **msg, t_symbol *backsym, unsigned int nbackmsg, t_atom *backmsg, const char *default_choice);
void pdgui_check(const char *receiver, unsigned int nmsg, const char **msg, const char *question, const char *default_choice);
void pdgui_canvas_editmode(t_canvas *canvas, int editmode);
void pdgui_pastetext(t_canvas *canvas);

/* logging / clipboard */
void pdgui_pdwindow_post(const char *msg);
void pdgui_pdwindow_logpost(void *owner, int level, const char *msg);
void pdgui_clipboard_clear(void);
void pdgui_clipboard_append(int size, const char *buf);

/* */

#endif /* G_API_H */
