/* GTK stub backend for g_api.
 * Provides no-op/logging implementations so Pd can link without the Tk
 * transport while a real GTK/Cairo backend is developed.
 */

#include "g_api.h"

#define GTK_UNUSED(x) (void)(x)

static void gtk_stub(const char *func)
{
    post("GTK backend stub: %s", func);
}

/* text editor / text window helpers */
void pdgui_textwindow_clear(void *owner)
{ GTK_UNUSED(owner); gtk_stub(__func__); }

void pdgui_textwindow_append(void *owner, const char *text_utf8)
{ GTK_UNUSED(owner); GTK_UNUSED(text_utf8); gtk_stub(__func__); }

void pdgui_textwindow_append_atoms(void *owner, int argc, t_atom *argv)
{ GTK_UNUSED(owner); GTK_UNUSED(argc); GTK_UNUSED(argv); gtk_stub(__func__); }

void pdgui_textwindow_set_dirty(void *owner, int dirty)
{ GTK_UNUSED(owner); GTK_UNUSED(dirty); gtk_stub(__func__); }

void pdgui_textwindow_open(void *owner, const char *geometry, const char *title, int fontsize)
{ GTK_UNUSED(owner); GTK_UNUSED(geometry); GTK_UNUSED(title); GTK_UNUSED(fontsize); gtk_stub(__func__); }

void pdgui_textwindow_close(void *owner)
{ GTK_UNUSED(owner); gtk_stub(__func__); }

void pdgui_textwindow_deiconify(void *owner)
{ GTK_UNUSED(owner); gtk_stub(__func__); }

void pdgui_textwindow_raise(void *owner)
{ GTK_UNUSED(owner); gtk_stub(__func__); }

void pdgui_textwindow_focus_widget(const char *widget_path)
{ GTK_UNUSED(widget_path); gtk_stub(__func__); }

void pdgui_textwindow_destroy(void *owner)
{ GTK_UNUSED(owner); gtk_stub(__func__); }

void pdgui_window_focus(t_canvas *canvas)
{ GTK_UNUSED(canvas); gtk_stub(__func__); }

/* toplevel window helpers */
void pdgui_window_destroy(const char *window_id)
{ GTK_UNUSED(window_id); gtk_stub(__func__); }

void pdgui_canvas_destroy(t_canvas *canvas)
{ GTK_UNUSED(canvas); gtk_stub(__func__); }

/* canvas drawing helpers */
void pdgui_canvas_coords4(t_canvas *c, const char *tag, int x1, int y1, int x2, int y2)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); gtk_stub(__func__); }

void pdgui_canvas_coords2(t_canvas *c, const char *tag, int x, int y)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(x); GTK_UNUSED(y); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_int(t_canvas *c, const char *tag, const char *option, int value)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(option); GTK_UNUSED(value); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_color(t_canvas *c, const char *tag, const char *option, int color)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(option); GTK_UNUSED(color); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_font_and_color(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms, const char *color_option, int color)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(natoms); GTK_UNUSED(fontatoms); GTK_UNUSED(color_option); GTK_UNUSED(color); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_font(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(natoms); GTK_UNUSED(fontatoms); gtk_stub(__func__); }

void pdgui_canvas_create_rectangle(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_rectangle_filled_outline(t_canvas *c, int x1, int y1, int x2, int y2, int fill, int outline, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(fill); GTK_UNUSED(outline); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_oval(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_text(t_canvas *c, int x, int y, const char *anchor, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x); GTK_UNUSED(y); GTK_UNUSED(anchor); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_delete(t_canvas *c, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_canvas_move(t_canvas *c, const char *tag, int dx, int dy)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(dx); GTK_UNUSED(dy); gtk_stub(__func__); }

void pdgui_canvas_lower(t_canvas *c, const char *tag, const char *below)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(below); gtk_stub(__func__); }

void pdgui_canvas_raise(t_canvas *c, const char *tag, const char *above)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(above); gtk_stub(__func__); }

/* dialogs / configuration */
void pdgui_dialog_audio_set_configuration(int ndevI, const char **devicesI, int nusedI, const t_float *usedI, int nchI, const t_float *chI,
    int ndevO, const char **devicesO, int nusedO, const t_float *usedO, int nchO, const t_float *chO,
    const char *srate, const char *blocksize, int advance, const char *callback, int canmulti)
{ GTK_UNUSED(ndevI); GTK_UNUSED(devicesI); GTK_UNUSED(nusedI); GTK_UNUSED(usedI); GTK_UNUSED(nchI); GTK_UNUSED(chI); GTK_UNUSED(ndevO); GTK_UNUSED(devicesO); GTK_UNUSED(nusedO); GTK_UNUSED(usedO); GTK_UNUSED(nchO); GTK_UNUSED(chO); GTK_UNUSED(srate); GTK_UNUSED(blocksize); GTK_UNUSED(advance); GTK_UNUSED(callback); GTK_UNUSED(canmulti); gtk_stub(__func__); }

void pdgui_dialog_audio_refresh_ui(void)
{ gtk_stub(__func__); }

void pdgui_dialog_midi_set_configuration(int api, int ndevI, const char **devicesI, int nusedI, const t_float *usedI,
    int ndevO, const char **devicesO, int nusedO, const t_float *usedO)
{ GTK_UNUSED(api); GTK_UNUSED(ndevI); GTK_UNUSED(devicesI); GTK_UNUSED(nusedI); GTK_UNUSED(usedI); GTK_UNUSED(ndevO); GTK_UNUSED(devicesO); GTK_UNUSED(nusedO); GTK_UNUSED(usedO); gtk_stub(__func__); }

void pdgui_plugin_dispatch(int argc, t_atom *argv)
{ GTK_UNUSED(argc); GTK_UNUSED(argv); gtk_stub(__func__); }

void pdgui_menus_update_window_menu(void)
{ gtk_stub(__func__); }

void pdgui_canvas_reflecttitle(t_canvas *x, const char *dir, const char *name, const char *suffix, int dirty)
{ GTK_UNUSED(x); GTK_UNUSED(dir); GTK_UNUSED(name); GTK_UNUSED(suffix); GTK_UNUSED(dirty); gtk_stub(__func__); }

void pdgui_canvas_create_line(t_canvas *c, int x1, int y1, int x2, int y2, int width, int color, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(width); GTK_UNUSED(color); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_width(t_canvas *c, int x1, int y1, int x2, int y2, int width, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(width); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_basic(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_fill(t_canvas *c, int x1, int y1, int x2, int y2, int color, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(color); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_gop(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int color, int width, const char *capstyle, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(x3); GTK_UNUSED(y3); GTK_UNUSED(x4); GTK_UNUSED(y4); GTK_UNUSED(x5); GTK_UNUSED(y5); GTK_UNUSED(color); GTK_UNUSED(width); GTK_UNUSED(capstyle); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_canvas_delete_all(t_canvas *c)
{ GTK_UNUSED(c); gtk_stub(__func__); }

void pdgui_canvas_getscroll(t_canvas *c)
{ GTK_UNUSED(c); gtk_stub(__func__); }

void pdgui_pdwindow_busyrelease(void)
{ gtk_stub(__func__); }

void pdgui_undomenu(t_canvas *c, const char *undo_action, const char *redo_action)
{ GTK_UNUSED(c); GTK_UNUSED(undo_action); GTK_UNUSED(redo_action); gtk_stub(__func__); }

void pdgui_canvas_create_polygon_opts(t_canvas *c, int width, int fill, int outline, int smooth, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(width); GTK_UNUSED(fill); GTK_UNUSED(outline); GTK_UNUSED(smooth); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_smooth(t_canvas *c, int x1, int y1, int x2, int y2, double width, int color, int smooth, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(width); GTK_UNUSED(color); GTK_UNUSED(smooth); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_rectangle_full(t_canvas *c, int x1, int y1, int x2, int y2, int fill, double width, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(fill); GTK_UNUSED(width); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_polygon_rect(t_canvas *c, int x1, int y1, int x2, int y2, int width, const char *fill, const char *joinstyle, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(width); GTK_UNUSED(fill); GTK_UNUSED(joinstyle); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_poly(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, const char *capstyle, int color, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(x3); GTK_UNUSED(y3); GTK_UNUSED(x4); GTK_UNUSED(y4); GTK_UNUSED(x5); GTK_UNUSED(y5); GTK_UNUSED(width); GTK_UNUSED(capstyle); GTK_UNUSED(color); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_line_poly_tag(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, int color, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(x3); GTK_UNUSED(y3); GTK_UNUSED(x4); GTK_UNUSED(y4); GTK_UNUSED(x5); GTK_UNUSED(y5); GTK_UNUSED(width); GTK_UNUSED(color); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_canvas_create_line_coords_cap(t_canvas *c, int ncoords, const int *coords, int width, int color, const char *capstyle, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(ncoords); GTK_UNUSED(coords); GTK_UNUSED(width); GTK_UNUSED(color); GTK_UNUSED(capstyle); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_create_rectangle_tag(t_canvas *c, int x1, int y1, int x2, int y2, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(x1); GTK_UNUSED(y1); GTK_UNUSED(x2); GTK_UNUSED(y2); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_canvas_create_polygon_tags(t_canvas *c, int x, int y, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x); GTK_UNUSED(y); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_coords_floatwords(t_canvas *c, const char *tag, int npoints2, t_float *coords)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(npoints2); GTK_UNUSED(coords); gtk_stub(__func__); }

void pdgui_canvas_coords_intlist(t_canvas *c, const char *tag, int ncoords, const int *coords)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(ncoords); GTK_UNUSED(coords); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_fill_outline(t_canvas *c, const char *tag, int fill, int outline)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(fill); GTK_UNUSED(outline); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_fill(t_canvas *c, const char *tag, int fill)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(fill); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_width_fill(t_canvas *c, const char *tag, int width, int fill)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(width); GTK_UNUSED(fill); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_width_fill_outline(t_canvas *c, const char *tag, int width, int fill, int outline)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(width); GTK_UNUSED(fill); GTK_UNUSED(outline); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_text_font_color(t_canvas *c, const char *tag, const char *text, int natoms, t_atom *fontatoms, int color)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(text); GTK_UNUSED(natoms); GTK_UNUSED(fontatoms); GTK_UNUSED(color); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_fill_text(t_canvas *c, const char *tag, int fill, const char *text)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(fill); GTK_UNUSED(text); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_text(t_canvas *c, const char *tag, const char *text)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(text); gtk_stub(__func__); }

void pdgui_canvas_create_text_full(t_canvas *c, int x, int y, const char *anchor, int fill, const char *text, int natoms, t_atom *fontatoms, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(x); GTK_UNUSED(y); GTK_UNUSED(anchor); GTK_UNUSED(fill); GTK_UNUSED(text); GTK_UNUSED(natoms); GTK_UNUSED(fontatoms); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_width(t_canvas *c, const char *tag, int width)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(width); gtk_stub(__func__); }

void pdgui_canvas_itemconfigure_dash(t_canvas *c, const char *tag, const char *dashspec)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(dashspec); gtk_stub(__func__); }

void pdgui_canvas_create_line_dashed(t_canvas *c, int ncoords, const int *coords, double width, int color, const char *capstyle, const char *dashspec, int ntags, char **tags)
{ GTK_UNUSED(c); GTK_UNUSED(ncoords); GTK_UNUSED(coords); GTK_UNUSED(width); GTK_UNUSED(color); GTK_UNUSED(capstyle); GTK_UNUSED(dashspec); GTK_UNUSED(ntags); GTK_UNUSED(tags); gtk_stub(__func__); }

void pdgui_canvas_raise_tag(t_canvas *c, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_text_new(t_canvas *c, int ntags, char **tags, int x, int y, const char *text, int fontsize, int color)
{ GTK_UNUSED(c); GTK_UNUSED(ntags); GTK_UNUSED(tags); GTK_UNUSED(x); GTK_UNUSED(y); GTK_UNUSED(text); GTK_UNUSED(fontsize); GTK_UNUSED(color); gtk_stub(__func__); }

void pdgui_text_new_dbl(t_canvas *c, int ntags, char **tags, double x, double y, const char *text, int fontsize, int color)
{ GTK_UNUSED(c); GTK_UNUSED(ntags); GTK_UNUSED(tags); GTK_UNUSED(x); GTK_UNUSED(y); GTK_UNUSED(text); GTK_UNUSED(fontsize); GTK_UNUSED(color); gtk_stub(__func__); }

void pdgui_text_set(t_canvas *c, const char *tag, const char *text)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(text); gtk_stub(__func__); }

void pdgui_text_select_from(t_canvas *c, const char *tag, int index)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(index); gtk_stub(__func__); }

void pdgui_text_select_to(t_canvas *c, const char *tag, int index)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(index); gtk_stub(__func__); }

void pdgui_text_select_clear(t_canvas *c)
{ GTK_UNUSED(c); gtk_stub(__func__); }

void pdgui_text_focus(t_canvas *c, const char *tag)
{ GTK_UNUSED(c); GTK_UNUSED(tag); gtk_stub(__func__); }

void pdgui_text_focus_none(t_canvas *c)
{ GTK_UNUSED(c); gtk_stub(__func__); }

void pdgui_text_icursor(t_canvas *c, const char *tag, int index)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(index); gtk_stub(__func__); }

void pdgui_text_editing(t_canvas *c, const char *tag, int on)
{ GTK_UNUSED(c); GTK_UNUSED(tag); GTK_UNUSED(on); gtk_stub(__func__); }

void pdgui_pd_audio_state(int on)
{ GTK_UNUSED(on); gtk_stub(__func__); }

void pdgui_pdwindow_add_missingobject(void *owner, const char *symname)
{ GTK_UNUSED(owner); GTK_UNUSED(symname); gtk_stub(__func__); }

void pdgui_dialog_preferences_create(void)
{ gtk_stub(__func__); }

void pdgui_canvas_raise_window(t_canvas *canvas)
{ GTK_UNUSED(canvas); gtk_stub(__func__); }

void pdgui_canvas_new(t_canvas *canvas, int width, int height, const char *winpos, int edit)
{ GTK_UNUSED(canvas); GTK_UNUSED(width); GTK_UNUSED(height); GTK_UNUSED(winpos); GTK_UNUSED(edit); gtk_stub(__func__); }

void pdgui_canvas_new_color(t_canvas *canvas, int width, int height, const char *winpos, int edit, int bgcolor, int fgcolor)
{ GTK_UNUSED(canvas); GTK_UNUSED(width); GTK_UNUSED(height); GTK_UNUSED(winpos); GTK_UNUSED(edit); GTK_UNUSED(bgcolor); GTK_UNUSED(fgcolor); gtk_stub(__func__); }

void pdgui_canvas_setparents(t_canvas *canvas, unsigned int nparents, t_canvas **parents)
{ GTK_UNUSED(canvas); GTK_UNUSED(nparents); GTK_UNUSED(parents); gtk_stub(__func__); }

void pdgui_canvas_menuclose(t_canvas *canvas, t_symbol *winsym, int natoms, t_atom *atoms)
{ GTK_UNUSED(canvas); GTK_UNUSED(winsym); GTK_UNUSED(natoms); GTK_UNUSED(atoms); gtk_stub(__func__); }

void pdgui_canvas_popup(t_canvas *canvas, int xpos, int ypos, int canprop, int canopen)
{ GTK_UNUSED(canvas); GTK_UNUSED(xpos); GTK_UNUSED(ypos); GTK_UNUSED(canprop); GTK_UNUSED(canopen); gtk_stub(__func__); }

void pdgui_canvas_cords_to_foreground(t_canvas *canvas, int on)
{ GTK_UNUSED(canvas); GTK_UNUSED(on); gtk_stub(__func__); }

void pdgui_canvas_configure_cursor(t_canvas *canvas, const char *cursor)
{ GTK_UNUSED(canvas); GTK_UNUSED(cursor); gtk_stub(__func__); }

void pdgui_canvas_postscript_file(t_canvas *canvas, const char *filename)
{ GTK_UNUSED(canvas); GTK_UNUSED(filename); gtk_stub(__func__); }

void pdgui_canvas_showfindresult(t_canvas *canvas, int found, int findindex, int myindex)
{ GTK_UNUSED(canvas); GTK_UNUSED(found); GTK_UNUSED(findindex); GTK_UNUSED(myindex); gtk_stub(__func__); }

void pdgui_canvas_setmouse(t_canvas *canvas, int hotspot, int ypos)
{ GTK_UNUSED(canvas); GTK_UNUSED(hotspot); GTK_UNUSED(ypos); gtk_stub(__func__); }

void pdgui_canvas_saveas(t_canvas *canvas, const char *name, const char *dir, int destroy)
{ GTK_UNUSED(canvas); GTK_UNUSED(name); GTK_UNUSED(dir); GTK_UNUSED(destroy); gtk_stub(__func__); }

void pdgui_openpanel(const char *label, const char *path, int mode, t_canvas *canvas)
{ GTK_UNUSED(label); GTK_UNUSED(path); GTK_UNUSED(mode); GTK_UNUSED(canvas); gtk_stub(__func__); }

void pdgui_savepanel(const char *label, const char *path, t_canvas *canvas)
{ GTK_UNUSED(label); GTK_UNUSED(path); GTK_UNUSED(canvas); gtk_stub(__func__); }

void pdgui_menu_openfile(const char *path)
{ GTK_UNUSED(path); gtk_stub(__func__); }

void pdgui_array_listview_setpage(const char *name, int page, int maxpage, int pagesize)
{ GTK_UNUSED(name); GTK_UNUSED(page); GTK_UNUSED(maxpage); GTK_UNUSED(pagesize); gtk_stub(__func__); }

void pdgui_array_listview_setdata(const char *name, int offset, int length, void *data)
{ GTK_UNUSED(name); GTK_UNUSED(offset); GTK_UNUSED(length); GTK_UNUSED(data); gtk_stub(__func__); }

void pdgui_array_listview_focus(const char *name, int top_item)
{ GTK_UNUSED(name); GTK_UNUSED(top_item); gtk_stub(__func__); }

void pdgui_array_listview_close(const char *name)
{ GTK_UNUSED(name); gtk_stub(__func__); }

void pdgui_array_listview_fillpage(const char *name)
{ GTK_UNUSED(name); gtk_stub(__func__); }

void pdgui_dialog_path_set_paths(unsigned int nsearch, const char **search, unsigned int ntemp, const char **temp,
    unsigned int nstatic, const char **staticpath)
{ GTK_UNUSED(nsearch); GTK_UNUSED(search); GTK_UNUSED(ntemp); GTK_UNUSED(temp); GTK_UNUSED(nstatic); GTK_UNUSED(staticpath); gtk_stub(__func__); }

void pdgui_dialog_startup_set_libraries(unsigned int nlibs, const char **libs)
{ GTK_UNUSED(nlibs); GTK_UNUSED(libs); gtk_stub(__func__); }

void pdgui_dialog_startup_set_flags(const char *flags)
{ GTK_UNUSED(flags); gtk_stub(__func__); }

void pdgui_update_audio_api(int api)
{ GTK_UNUSED(api); gtk_stub(__func__); }

void pdgui_update_midi_api(int api)
{ GTK_UNUSED(api); gtk_stub(__func__); }

void pdgui_update_dsp_state(int on)
{ GTK_UNUSED(on); gtk_stub(__func__); }

void pdgui_update_dio_state(int on)
{ GTK_UNUSED(on); gtk_stub(__func__); }

void pdgui_ping_watchdog(void)
{ gtk_stub(__func__); }

void pdgui_ping(void)
{ gtk_stub(__func__); }

void pdgui_deken_set_platform(const char *os, const char *cpu, double ptrsize_bits, double float_bits)
{ GTK_UNUSED(os); GTK_UNUSED(cpu); GTK_UNUSED(ptrsize_bits); GTK_UNUSED(float_bits); gtk_stub(__func__); }

void pdgui_dialog_canvas_set_text(const char *text)
{ GTK_UNUSED(text); gtk_stub(__func__); }

void pdgui_pd_texteditor(int size, const char *buf)
{ GTK_UNUSED(size); GTK_UNUSED(buf); gtk_stub(__func__); }

void pdgui_gui_raise(void *owner, const char *what)
{ GTK_UNUSED(owner); GTK_UNUSED(what); gtk_stub(__func__); }

void pdgui_gui_lower(void *owner, const char *what)
{ GTK_UNUSED(owner); GTK_UNUSED(what); gtk_stub(__func__); }

void pdgui_check_canvas(t_canvas *canvas, unsigned int nmsg, const char **msg, t_symbol *backsym, unsigned int nbackmsg, t_atom *backmsg, const char *default_choice)
{ GTK_UNUSED(canvas); GTK_UNUSED(nmsg); GTK_UNUSED(msg); GTK_UNUSED(backsym); GTK_UNUSED(nbackmsg); GTK_UNUSED(backmsg); GTK_UNUSED(default_choice); gtk_stub(__func__); }

void pdgui_check(const char *receiver, unsigned int nmsg, const char **msg, const char *question, const char *default_choice)
{ GTK_UNUSED(receiver); GTK_UNUSED(nmsg); GTK_UNUSED(msg); GTK_UNUSED(question); GTK_UNUSED(default_choice); gtk_stub(__func__); }

void pdgui_canvas_editmode(t_canvas *canvas, int editmode)
{ GTK_UNUSED(canvas); GTK_UNUSED(editmode); gtk_stub(__func__); }

void pdgui_pastetext(t_canvas *canvas)
{ GTK_UNUSED(canvas); gtk_stub(__func__); }

/* logging / clipboard */
void pdgui_pdwindow_post(const char *msg)
{ GTK_UNUSED(msg); gtk_stub(__func__); }

void pdgui_pdwindow_logpost(void *owner, int level, const char *msg)
{ GTK_UNUSED(owner); GTK_UNUSED(level); GTK_UNUSED(msg); gtk_stub(__func__); }

void pdgui_clipboard_clear(void)
{ gtk_stub(__func__); }

void pdgui_clipboard_append(int size, const char *buf)
{ GTK_UNUSED(size); GTK_UNUSED(buf); gtk_stub(__func__); }

