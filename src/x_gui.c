/* Copyright (c) 1997-2000 Miller Puckette.
* For information on usage and redistribution, and for a DISCLAIMER OF ALL
* WARRANTIES, see the file, "LICENSE.txt," in this distribution.  */

/* dialogs.  LATER, deal with the situation where the object goes
away before the panel does... */

#include "m_pd.h"
#include "g_canvas.h"
#include "s_stuff.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#include "m_private_utils.h"

/* --------------------- graphics responder  ---------------- */

/* gfxstub_* are deprecated for externals and shouldn't be used directly within Pd.
   however, the we do use them for implementing the high-level
   communication pdgui_stub_*(), so we do not want the compiler to shout out loud.
 */
#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined _MSC_VER
#pragma warning( disable : 4996 )
#endif


/* make one of these if you want to put up a dialog window but want to be
protected from getting deleted and then having the dialog call you back.  In
this design the calling object doesn't have to keep the address of the dialog
window around; instead we keep a list of all open dialogs.  Any object that
might have dialogs, when it is deleted, simply checks down the dialog window
list and breaks off any dialogs that might later have sent messages to it.
Only when the dialog window itself closes do we delete the gfxstub object. */

static t_class *gfxstub_class;

typedef struct _gfxstub
{
    t_pd x_pd;
    t_pd *x_owner;
    void *x_key;
    t_symbol *x_sym;
    t_binbuf *x_binbuf;
    struct _gfxstub *x_next;
    unsigned int x_custom:1;
    unsigned int x_inactive:1;
} t_gfxstub;

    /* create a new one.  the "key" is an address by which the owner
    will identify it later; if the owner only wants one dialog, this
    could just be a pointer to the owner itself.  The string "cmd"
    is a TK command to create the dialog, with "%s" embedded in
    it so we can provide a name by which the GUI can send us back
    messages; e.g., "pdtk_canvas_dofont %s 10". */

static t_symbol*gfxstub_symbol(t_gfxstub *x)
{
    char namebuf[80];
    sprintf(namebuf, ".gfxstub%lx", (t_int)x);
    return gensym(namebuf);
}

static t_gfxstub *gfxstub_make(t_pd *owner, void *key, int custom)
{
    t_gfxstub *x = (t_gfxstub *)pd_new(gfxstub_class);
    x->x_sym = gfxstub_symbol(x);
    pd_bind(&x->x_pd, x->x_sym);
    x->x_owner = owner;
    x->x_key = key;
    x->x_custom = custom;
    x->x_next = class_getinstancedata(gfxstub_class);
    class_setinstancedata(gfxstub_class, x, 0);
    return (x);
}

static int gfxstub_rawdialog(t_pdgui_dialogfn dialogfn, void *userdata,
    const char *cmd, const char *stub, ...)
{
    int accepted;
    va_list args;
    va_start(args, stub);
    accepted = dialogfn(userdata, cmd, stub, 0, args);
    va_end(args);
    return (accepted);
}

void gfxstub_new(t_pd *owner, void *key, const char *cmd)
{
    char buf[4*MAXPDSTRING];
    char sprintfbuf[MAXPDSTRING];
    const char *afterpercent;
    t_int afterpercentlen;
    t_gfxstub *x;
    void *userdata;
    int custom = (pdgui_get_vmessfn(&userdata) != 0);
    t_pdgui_dialogfn dialogfn = pdgui_get_dialogfn();
    if (custom && !dialogfn)
        return;
    gfxstub_deleteforkey(key);
    if (!custom && strlen(cmd) + 50 > 4*MAXPDSTRING)
    {
        bug("dialog too long");
        bug("%s", cmd);
        return;
    }
    x = gfxstub_make(owner, key, custom);
    if (custom)
    {
        if (!gfxstub_rawdialog(dialogfn, userdata, cmd, x->x_sym->s_name))
            pd_free(&x->x_pd);
        return;
    }
    /* only replace first %s so sprintf() doesn't crash */
    afterpercent = strchr(cmd, '%') + 2;
    afterpercentlen = afterpercent - cmd;
    strncpy(sprintfbuf, cmd, afterpercentlen);
    sprintfbuf[afterpercentlen] = '\0';
    sprintf(buf, sprintfbuf, x->x_sym->s_name);
    strncat(buf, afterpercent, (4*MAXPDSTRING) - afterpercentlen);
    sys_gui(buf);
}

static void gfxstub_offlist(t_gfxstub *x)
{
    t_gfxstub *head = class_getinstancedata(gfxstub_class);
    t_gfxstub **link;
    for (link = &head; *link; link = &(*link)->x_next)
        if (*link == x)
    {
        *link = x->x_next;
        class_setinstancedata(gfxstub_class, head, 0);
        break;
    }
}

    /* if the owner disappears, we still may have to stay around until our
    dialog window signs off.  Anyway we can now tell the GUI to destroy the
    window.  */
void gfxstub_deleteforkey(void *key)
{
    t_gfxstub *y;
    int didit = 1;
    while (didit)
    {
        didit = 0;
        for (y = class_getinstancedata(gfxstub_class); y; y = y->x_next)
        {
            if (y->x_key == key && !y->x_inactive)
            {
                y->x_owner = 0;
                    /* Keep custom stubs available for signoff or shutdown. */
                if (y->x_custom)
                    y->x_inactive = 1;
                else
                    gfxstub_offlist(y);
                pdgui_vmess("destroy", "s", y->x_sym->s_name);
                didit = 1;
                break;
            }
        }
    }
}

/* --------- pd messages for gfxstub (these come from the GUI) ---------- */

    /* "cancel" to request that we close the dialog window. */
static void gfxstub_cancel(t_gfxstub *x)
{
    if (!x->x_inactive)
        gfxstub_deleteforkey(x->x_key);
}

    /* "signoff" comes from the GUI to say the dialog window closed. */
static void gfxstub_signoff(t_gfxstub *x)
{
    pd_free(&x->x_pd);
}

    /* a series of "data" messages rebuilds a scalar */
static void gfxstub_data(t_gfxstub *x, t_symbol *s, int argc, t_atom *argv)
{
    if (!x->x_owner)
        return;
    if (!x->x_binbuf)
        x->x_binbuf = binbuf_new();
    binbuf_add(x->x_binbuf, argc, argv);
    binbuf_addsemi(x->x_binbuf);
}
    /* the "end" message terminates rebuilding the scalar */
static void gfxstub_end(t_gfxstub *x)
{
    t_binbuf *b = x->x_binbuf;
    x->x_binbuf = 0;
    if (x->x_owner)
        canvas_dataproperties((t_canvas *)x->x_owner, (t_scalar *)x->x_key, b);
    if (b)
        binbuf_free(b);
}

    /* anything else is a message from the dialog window to the owner;
    just forward it. */
static void gfxstub_anything(t_gfxstub *x, t_symbol *s, int argc, t_atom *argv)
{
    if (x->x_owner)
        pd_typedmess(x->x_owner, s, argc, argv);
}

static void gfxstub_free(t_gfxstub *x)
{
    gfxstub_offlist(x);
    if (x->x_binbuf)
        binbuf_free(x->x_binbuf);
    pd_unbind(&x->x_pd, x->x_sym);
}

void pdgui_stub_closecustom(void)
{
    t_gfxstub *x, *next;
    for (x = class_getinstancedata(gfxstub_class); x; x = next)
    {
        next = x->x_next;
        if (x->x_custom)
            pd_free(&x->x_pd);
    }
}

static void gfxstub_setup(void)
{
    gfxstub_class = class_new(gensym("gfxstub"), 0, (t_method)gfxstub_free,
        sizeof(t_gfxstub), CLASS_PD, 0);
    class_addanything(gfxstub_class, gfxstub_anything);
    class_addmethod(gfxstub_class, (t_method)gfxstub_signoff,
        gensym("signoff"), 0);
    class_addmethod(gfxstub_class, (t_method)gfxstub_data,
        gensym("data"), A_GIMME, 0);
    class_addmethod(gfxstub_class, (t_method)gfxstub_end,
        gensym("end"), 0);
    class_addmethod(gfxstub_class, (t_method)gfxstub_cancel,
        gensym("cancel"), 0);
}

/* pdgui_*mess() are from s_inter_gui.c */
void pdgui_startmess(void);
void pdgui_vamess(const char* message, const char* format, va_list args);
void pdgui_endmess(void);

static void _pdguistub_vamess(const char*dest, const char*fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    pdgui_vamess(dest, fmt, args);
    va_end(args);
}
void pdgui_stub_vnew(t_pd *owner, const char* destination, void *key, const char* fmt, ...)
{
    t_gfxstub *x;
    va_list args;
    void *userdata;
    int custom = (pdgui_get_vmessfn(&userdata) != 0);
    t_pdgui_dialogfn dialogfn = pdgui_get_dialogfn();

    if (custom && !dialogfn)
        return;
    gfxstub_deleteforkey(key);
    x = gfxstub_make(owner, key, custom);
    if (custom)
    {
        int accepted;
        va_start(args, fmt);
        accepted = dialogfn(userdata, destination, x->x_sym->s_name, fmt, args);
        va_end(args);
        if (!accepted)
            pd_free(&x->x_pd);
        return;
    }

    pdgui_startmess();
    _pdguistub_vamess(destination, "s", x->x_sym->s_name);
    va_start(args, fmt);
    pdgui_vamess(0, fmt, args);
    va_end(args);
    pdgui_endmess();


}
void pdgui_stub_deleteforkey(void *key)
{
    gfxstub_deleteforkey(key);
}

/* -------------------------- openpanel ------------------------------ */

static t_class *openpanel_class;

typedef struct _openpanel
{
    t_object x_obj;
    t_canvas *x_canvas;
    t_symbol *x_s;
    int x_mode; /* 0: file, 1: folder, 2: multiple files */
} t_openpanel;

static void *openpanel_new(t_floatarg mode)
{
    char buf[50];
    int m = (int)mode;
    t_openpanel *x = (t_openpanel *)pd_new(openpanel_class);
    x->x_mode = (mode < 0 || mode > 2) ? 0 : mode;
    sprintf(buf, "d%lx", (t_int)x);
    x->x_s = gensym(buf);
    x->x_canvas = canvas_getcurrent();
    pd_bind(&x->x_obj.ob_pd, x->x_s);
    outlet_new(&x->x_obj, &s_symbol);
    return (x);
}

static void openpanel_symbol(t_openpanel *x, t_symbol *s)
{
    const char *path = (s && s->s_name) ? s->s_name : "\"\"";
    pdgui_vmess("pdtk_openpanel", "ssic",
        x->x_s->s_name, path, x->x_mode, glist_getcanvas(x->x_canvas));
}

static void openpanel_bang(t_openpanel *x)
{
    openpanel_symbol(x, &s_);
}

static void openpanel_callback(t_openpanel *x, t_symbol *s, int argc, t_atom *argv)
{
    if (x->x_mode != 2) /* single file or folder */
    {
        if (argc == 1 && argv->a_type == A_SYMBOL)
            outlet_symbol(x->x_obj.ob_outlet, argv->a_w.w_symbol);
        else
            bug("openpanel_callback");
    }
    else /* list of files */
        outlet_list(x->x_obj.ob_outlet, s, argc, argv);
}

static void openpanel_free(t_openpanel *x)
{
    pd_unbind(&x->x_obj.ob_pd, x->x_s);
}

static void openpanel_setup(void)
{
    openpanel_class = class_new(gensym("openpanel"),
        (t_newmethod)openpanel_new, (t_method)openpanel_free,
        sizeof(t_openpanel), 0, A_DEFFLOAT, 0);
    class_addbang(openpanel_class, openpanel_bang);
    class_addsymbol(openpanel_class, openpanel_symbol);
    class_addmethod(openpanel_class, (t_method)openpanel_callback,
        gensym("callback"), A_GIMME, 0);
}

/* -------------------------- savepanel ------------------------------ */

static t_class *savepanel_class;

typedef struct _savepanel
{
    t_object x_obj;
    t_canvas *x_canvas;
    t_symbol *x_s;
} t_savepanel;

static void *savepanel_new(void)
{
    char buf[50];
    t_savepanel *x = (t_savepanel *)pd_new(savepanel_class);
    sprintf(buf, "d%lx", (t_int)x);
    x->x_s = gensym(buf);
    x->x_canvas = canvas_getcurrent();
    pd_bind(&x->x_obj.ob_pd, x->x_s);
    outlet_new(&x->x_obj, &s_symbol);
    return (x);
}

static void savepanel_symbol(t_savepanel *x, t_symbol *s)
{
    const char *path = (s && s->s_name) ? s->s_name : "\"\"";
    pdgui_vmess("pdtk_savepanel", "ssc",
        x->x_s->s_name, path, glist_getcanvas(x->x_canvas));
}

static void savepanel_bang(t_savepanel *x)
{
    savepanel_symbol(x, &s_);
}

static void savepanel_callback(t_savepanel *x, t_symbol *s)
{
    outlet_symbol(x->x_obj.ob_outlet, s);
}

static void savepanel_free(t_savepanel *x)
{
    pd_unbind(&x->x_obj.ob_pd, x->x_s);
}

static void savepanel_setup(void)
{
    savepanel_class = class_new(gensym("savepanel"),
        (t_newmethod)savepanel_new, (t_method)savepanel_free,
        sizeof(t_savepanel), 0, 0);
    class_addbang(savepanel_class, savepanel_bang);
    class_addsymbol(savepanel_class, savepanel_symbol);
    class_addmethod(savepanel_class, (t_method)savepanel_callback,
        gensym("callback"), A_SYMBOL, 0);
}

/* ---------------------- key and its relatives ------------------ */

static t_class *key_class, *keyup_class, *keyname_class;

typedef struct _key
{
    t_object x_obj;
} t_key;

static void *key_new(void)
{
    t_key *x = (t_key *)pd_new(key_class);
    outlet_new(&x->x_obj, &s_float);
    pd_bind(&x->x_obj.ob_pd, gensym("#key"));
    return (x);
}

static void key_float(t_key *x, t_floatarg f)
{
    outlet_float(x->x_obj.ob_outlet, f);
}

static void key_free(t_key *x)
{
    pd_unbind(&x->x_obj.ob_pd, gensym("#key"));
}

typedef struct _keyup
{
    t_object x_obj;
} t_keyup;

static void *keyup_new(void)
{
    t_keyup *x = (t_keyup *)pd_new(keyup_class);
    outlet_new(&x->x_obj, &s_float);
    pd_bind(&x->x_obj.ob_pd, gensym("#keyup"));
    return (x);
}

static void keyup_float(t_keyup *x, t_floatarg f)
{
    outlet_float(x->x_obj.ob_outlet, f);
}

static void keyup_free(t_keyup *x)
{
    pd_unbind(&x->x_obj.ob_pd, gensym("#keyup"));
}

typedef struct _keyname
{
    t_object x_obj;
    t_outlet *x_outlet1;
    t_outlet *x_outlet2;
} t_keyname;

static void *keyname_new(void)
{
    t_keyname *x = (t_keyname *)pd_new(keyname_class);
    x->x_outlet1 = outlet_new(&x->x_obj, &s_float);
    x->x_outlet2 = outlet_new(&x->x_obj, &s_symbol);
    pd_bind(&x->x_obj.ob_pd, gensym("#keyname"));
    return (x);
}

static void keyname_list(t_keyname *x, t_symbol *s, int ac, t_atom *av)
{
    outlet_symbol(x->x_outlet2, atom_getsymbolarg(1, ac, av));
    outlet_float(x->x_outlet1, atom_getfloatarg(0, ac, av));
}

static void keyname_free(t_keyname *x)
{
    pd_unbind(&x->x_obj.ob_pd, gensym("#keyname"));
}

static void key_setup(void)
{
    key_class = class_new(gensym("key"),
        (t_newmethod)key_new, (t_method)key_free,
        sizeof(t_key), CLASS_NOINLET, 0);
    class_addfloat(key_class, key_float);
    class_sethelpsymbol(key_class, gensym("key-input"));

    keyup_class = class_new(gensym("keyup"),
        (t_newmethod)keyup_new, (t_method)keyup_free,
        sizeof(t_keyup), CLASS_NOINLET, 0);
    class_addfloat(keyup_class, keyup_float);
    class_sethelpsymbol(keyup_class, gensym("key-input"));

    keyname_class = class_new(gensym("keyname"),
        (t_newmethod)keyname_new, (t_method)keyname_free,
        sizeof(t_keyname), CLASS_NOINLET, 0);
    class_addlist(keyname_class, keyname_list);
    class_sethelpsymbol(keyname_class, gensym("key-input"));
}

/* ------------------------ pdcontrol --------------------------------- */

static t_class *pdcontrol_class;

typedef struct _pdcontrol
{
    t_object x_obj;
    t_canvas *x_canvas;
    t_outlet *x_outlet;
} t_pdcontrol;

static void *pdcontrol_new( void)
{
    t_pdcontrol *x = (t_pdcontrol *)pd_new(pdcontrol_class);
    x->x_canvas = canvas_getcurrent();
    x->x_outlet = outlet_new(&x->x_obj, 0);
    return (x);
}

    /* output containing directory of patch.  optional args:
    1. a number, zero for this patch, one for the parent, etc.;
    2. a symbol to concatenate onto the directory; */

static void pdcontrol_dir(t_pdcontrol *x, t_symbol *s, t_floatarg f)
{
    t_canvas *c = x->x_canvas;
    int i;
    for (i = 0; i < (int)f; i++)
    {
        while (!c->gl_env)  /* back up to containing canvas or abstraction */
            c = c->gl_owner;
        if (c->gl_owner)    /* back up one more into an owner if any */
            c = c->gl_owner;
    }
    if (*s->s_name)
    {
        char buf[MAXPDSTRING];
        pd_snprintf(buf, MAXPDSTRING, "%s/%s",
            canvas_getdir(c)->s_name, s->s_name);
        buf[MAXPDSTRING-1] = 0;
        outlet_symbol(x->x_outlet, gensym(buf));
    }
    else outlet_symbol(x->x_outlet, canvas_getdir(c));
}

static void pdcontrol_args(t_pdcontrol *x, t_floatarg f)
{
    t_canvas *c = x->x_canvas;
    int i;
    int argc;
    t_atom *argv;
    for (i = 0; i < (int)f; i++)
    {
        while (!c->gl_env)  /* back up to containing canvas or abstraction */
            c = c->gl_owner;
        if (c->gl_owner)    /* back up one more into an owner if any */
            c = c->gl_owner;
    }
    canvas_setcurrent(c);
    canvas_getargs(&argc, &argv);
    canvas_unsetcurrent(c);
    outlet_list(x->x_outlet, &s_list, argc, argv);
}

static void pdcontrol_browse(t_pdcontrol *x, t_symbol *s)
{
    pdgui_vmess("::pd_menucommands::menu_openfile", "s", s->s_name);
}

static void pdcontrol_isvisible(t_pdcontrol *x)
{
    outlet_float(x->x_outlet, glist_isvisible(x->x_canvas));
}

static void pdcontrol_sendcanvas(t_pdcontrol *x, t_symbol *s,
    int argc, t_atom *argv)
{
    if (argc && argv[0].a_type == A_SYMBOL)
        typedmess((t_pd *)(x->x_canvas), argv[0].a_w.w_symbol, argc-1, argv+1);
    else pd_error(x, "pdcontrol_sendcanvas: first argument not a symbol");
}

static void pdcontrol_setup(void)
{
    pdcontrol_class = class_new(gensym("pdcontrol"),
        (t_newmethod)pdcontrol_new, 0, sizeof(t_pdcontrol), 0, 0);
    class_addmethod(pdcontrol_class, (t_method)pdcontrol_dir,
        gensym("dir"), A_DEFFLOAT, A_DEFSYMBOL, 0);
    class_addmethod(pdcontrol_class, (t_method)pdcontrol_args,
        gensym("args"), A_DEFFLOAT, 0);
    class_addmethod(pdcontrol_class, (t_method)pdcontrol_browse,
        gensym("browse"), A_SYMBOL, 0);
    class_addmethod(pdcontrol_class, (t_method)pdcontrol_isvisible,
        gensym("isvisible"), 0);
    class_addmethod(pdcontrol_class, (t_method)pdcontrol_sendcanvas,
        gensym("sendcanvas"), A_GIMME, 0);
}

/* -------------------------- setup routine ------------------------------ */

void x_gui_setup(void)
{
    gfxstub_setup();
    openpanel_setup();
    savepanel_setup();
    key_setup();
    pdcontrol_setup();
}
