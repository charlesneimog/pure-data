/* GUI abstraction wrappers for pdgui_vmess.
 * These helpers centralize Tcl/Tk message formatting so callers can
 * use typed functions instead of inline format strings.
 */

#include <stdlib.h>

#include "m_pd.h"
#include "s_stuff.h"
#include "g_api.h"



pdgui_ctx *pdgui_newctx(void)
{
    pdgui_ctx *c = (pdgui_ctx*)malloc(sizeof(pdgui_ctx));
    return c;
}


int pdgui_init(pdgui_ctx *ctx)
{
    char quotebuf[MAXPDSTRING];
    char apibuf[256], apibuf2[256];
    struct addrinfo *ailist = NULL, *ai;
    int sockfd = -1;
    int portno = -1;
#ifndef _WIN32
    int stdinpipe[2];
    pid_t childpid;
#endif /* _WIN32 */

    sys_init_fdpoll();

    if (sys_guisetportnumber)  /* GUI exists and sent us a port number */
    {
        int status;
#ifdef __APPLE__
            /* guisock might be 1 or 2, which will have offensive results
            if somebody writes to stdout or stderr - so we just open a few
            files to try to fill fds 0 through 2.  (I tried using dup()
            instead, which would seem the logical way to do this, but couldn't
            get it to work.) */
        int burnfd1 = open("/dev/null", 0), burnfd2 = open("/dev/null", 0),
            burnfd3 = open("/dev/null", 0);
        if (burnfd1 > 2)
            close(burnfd1);
        if (burnfd2 > 2)
            close(burnfd2);
        if (burnfd3 > 2)
            close(burnfd3);
#endif

        /* get addrinfo list using hostname & port */
        status = addrinfo_get_list(&ailist,
            LOCALHOST, sys_guisetportnumber, SOCK_STREAM);
        if (status != 0)
        {
            fprintf(stderr,
                "localhost not found (inet protocol not installed?)\n%s (%d)",
                gai_strerror(status), status);
            return (1);
        }

        /* Sort to IPv4 for now as the Pd gui uses IPv4. */
        addrinfo_sort_list(&ailist, addrinfo_ipv4_first);

        /* We don't know in advance whether the GUI uses IPv4 or IPv6,
           so we try both and pick the one which works. */
        for (ai = ailist; ai != NULL; ai = ai->ai_next)
        {
            /* create a socket */
            sockfd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
            if (sockfd < 0)
                continue;
#ifndef _WIN32
            if(fcntl(sockfd, F_SETFD, FD_CLOEXEC) < 0)
                perror("close-on-exec");
#endif
        #if 1
            if (socket_set_boolopt(sockfd, IPPROTO_TCP, TCP_NODELAY, 1) < 0)
                fprintf(stderr, "setsockopt (TCP_NODELAY) failed");
        #endif
            /* try to connect */
            if (socket_connect(sockfd, ai->ai_addr, ai->ai_addrlen, 10.f) < 0)
            {
                sys_closesocket(sockfd);
                sockfd = -1;
                continue;
            }
            /* this addr worked */
            break;
        }
        freeaddrinfo(ailist);

        /* confirm that we could connect */
        if (sockfd < 0)
        {
            sys_sockerror("connecting stream socket");
            return (1);
        }

        INTER->i_guisock = sockfd;
    }
    else    /* default behavior: start up the GUI ourselves. */
    {
        struct sockaddr_storage addr;
        int status;
#ifdef _WIN32
        char scriptbuf[MAXPDSTRING+30], wishbuf[MAXPDSTRING+30];
        STARTUPINFO si;
        PROCESS_INFORMATION pi;
#else
        const char *guicmd;
#endif
        char cmdbuf[4*MAXPDSTRING];
        /* get addrinfo list using hostname (get random port from OS) */
        status = addrinfo_get_list(&ailist, LOCALHOST, 0, SOCK_STREAM);
        if (status != 0)
        {
            fprintf(stderr,
                "localhost not found (inet protocol not installed?)\n%s (%d)",
                gai_strerror(status), status);
            return (1);
        }
        /* we prefer the IPv4 addresses because the GUI might not be IPv6 capable. */
        addrinfo_sort_list(&ailist, addrinfo_ipv4_first);
        /* try each addr until we find one that works */
        for (ai = ailist; ai != NULL; ai = ai->ai_next)
        {
            sockfd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
            if (sockfd < 0)
                continue;
#ifndef _WIN32
            if(fcntl(sockfd, F_SETFD, FD_CLOEXEC) < 0)
                perror("close-on-exec");
#endif
        #if 1
            /* ask OS to allow another process to reopen this port after we close it */
            if (socket_set_boolopt(sockfd, SOL_SOCKET, SO_REUSEADDR, 1) < 0)
                fprintf(stderr, "setsockopt (SO_REUSEADDR) failed\n");
        #endif
        #if 1
            /* stream (TCP) sockets are set NODELAY */
            if (socket_set_boolopt(sockfd, IPPROTO_TCP, TCP_NODELAY, 1) < 0)
                fprintf(stderr, "setsockopt (TCP_NODELAY) failed");
        #endif
            /* name the socket */
            if (bind(sockfd, ai->ai_addr, ai->ai_addrlen) < 0)
            {
                socket_close(sockfd);
                sockfd = -1;
                continue;
            }
            /* this addr worked */
            memcpy(&addr, ai->ai_addr, ai->ai_addrlen);
            break;
        }
        freeaddrinfo(ailist);

        /* confirm that socket/bind worked */
        if (sockfd < 0)
        {
            sys_sockerror("bind");
            return (1);
        }
        /* get the actual port number */
        portno = socket_get_port(sockfd);
        if (sys_verbose) fprintf(stderr, "port %d\n", portno);

#ifndef _WIN32
        if (sys_guicmd)
        {
            sprintf(cmdbuf, "\"%s\" %d\n", sys_guicmd, portno);
            guicmd = cmdbuf;
        }
        else
        {
#ifdef __APPLE__
            int i;
            struct stat statbuf;
            glob_t glob_buffer;
            char *homedir = getenv("HOME");
            char embed_glob[FILENAME_MAX];
            char home_filename[FILENAME_MAX];
            char *wish_paths[11] = {
 "(custom wish not defined)",
 "(did not find a home directory)",
 "/Applications/Utilities/Wish.app/Contents/MacOS/Wish",
 "/Applications/Utilities/Wish Shell.app/Contents/MacOS/Wish Shell",
 "/Applications/Wish.app/Contents/MacOS/Wish",
 "/Applications/Wish Shell.app/Contents/MacOS/Wish Shell",
 "/Library/Frameworks/Tk.framework/Resources/Wish.app/Contents/MacOS/Wish",
 "/Library/Frameworks/Tk.framework/Resources/Wish Shell.app/Contents/MacOS/Wish Shell",
 "/System/Library/Frameworks/Tk.framework/Resources/Wish.app/Contents/MacOS/Wish",
 "/System/Library/Frameworks/Tk.framework/Resources/Wish Shell.app/Contents/MacOS/Wish Shell",
 "/usr/bin/wish"
            };
            /* this glob is needed so the Wish executable can have the same
             * filename as the Pd.app, i.e. 'Pd-0.42-3.app' should have a Wish
             * executable called 'Pd-0.42-3.app/Contents/MacOS/Pd-0.42-3' */
            sprintf(embed_glob, "%s/../MacOS/Pd*", libdir);
            glob_buffer.gl_matchc = 1; /* we only need one match */
            glob(embed_glob, GLOB_LIMIT, NULL, &glob_buffer);
            /* If we are using a copy of Wish embedded in the Pd.app, then it
             * will automatically load pd-gui.tcl if that embedded Wish can
             * find ../Resources/Scripts/AppMain.tcl, then Wish doesn't want
             * to receive the pd-gui.tcl as an argument.  Otherwise it needs
             * to know how to find pd-gui.tcl */
            if (glob_buffer.gl_pathc > 0)
                sprintf(cmdbuf, "\"%s\" %d\n", glob_buffer.gl_pathv[0], portno);
            else
            {
                int wish_paths_count = sizeof(wish_paths)/sizeof(*wish_paths);
                #ifdef WISH
                    wish_paths[0] = WISH;
                #endif
                sprintf(home_filename,
                        "%s/Applications/Wish.app/Contents/MacOS/Wish",homedir);
                wish_paths[1] = home_filename;
                for(i=0; i<wish_paths_count; i++)
                {
                    if (sys_verbose)
                        fprintf(stderr, "Trying Wish at \"%s\"\n",
                            wish_paths[i]);
                    if (stat(wish_paths[i], &statbuf) >= 0)
                        break;
                }
                if(i>=wish_paths_count)
                {
                    fprintf(stderr, "sys_startgui couldn't find tcl/tk\n");
                    sys_closesocket(sockfd);
                    return (1);
                }
                sprintf(cmdbuf, "\"%s\" \"%s/%s/pd-gui.tcl\" %d\n",
                        wish_paths[i], libdir, PDGUIDIR, portno);
            }
#else /* __APPLE__ */
            /* sprintf the wish command with needed environment variables.
            For some reason the wish script fails if HOME isn't defined so
            if necessary we put that in here too. */
            sprintf(cmdbuf,
  "TCL_LIBRARY=\"%s/lib/tcl/library\" TK_LIBRARY=\"%s/lib/tk/library\"%s \
  " WISH " \"%s/" PDGUIDIR "/pd-gui.tcl\" %d\n",
                 libdir, libdir, (getenv("HOME") ? "" : " HOME=/tmp"),
                    libdir, portno);
#endif /* __APPLE__ */
            guicmd = cmdbuf;
        }
        if (sys_verbose)
            fprintf(stderr, "%s", guicmd);

        childpid = fork();
        if (childpid < 0)
        {
            if (errno) perror("sys_startgui");
            else fprintf(stderr, "sys_startgui failed\n");
            sys_closesocket(sockfd);
            return (1);
        }
        else if (!childpid)                     /* we're the child */
        {
            sys_closesocket(sockfd);     /* child doesn't listen */
            sys_set_priority(MODE_NRT);  /* child runs non-real-time */
#ifndef __APPLE__
// TODO this seems unneeded on any platform hans@eds.org
                /* the wish process in Unix will make a wish shell and
                    read/write standard in and out unless we close the
                    file descriptors.  Somehow this doesn't make the MAC OSX
                        version of Wish happy...*/
            if (pipe(stdinpipe) < 0)
                sys_sockerror("pipe");
            else
            {
                if (stdinpipe[0] != 0)
                {
                    close (0);
                    dup2(stdinpipe[0], 0);
                    close(stdinpipe[0]);
                }
            }
#endif /* NOT __APPLE__ */
            execl("/bin/sh", "sh", "-c", guicmd, (char*)0);
            perror("pd: exec");
            fprintf(stderr, "Perhaps tcl and tk aren't yet installed?\n");
            _exit(1);
       }
#else /* NOT _WIN32 */
        /* fprintf(stderr, "%s\n", libdir); */

        pd_snprintf(wishbuf, sizeof(wishbuf), "%s/" PDBINDIR WISH, libdir);
        sys_bashfilename(wishbuf, wishbuf);

        pd_snprintf(scriptbuf, sizeof(scriptbuf), "%s/" PDGUIDIR "/pd-gui.tcl", libdir);
        sys_bashfilename(scriptbuf, scriptbuf);

        pd_snprintf(cmdbuf, sizeof(cmdbuf), "%s \"%s\" %d", /* quote script path! */
            WISH, scriptbuf, portno);

        memset(&si, 0, sizeof(si));
        si.cb = sizeof(si);
            /* CHR: DETACHED_PROCESS makes sure that the GUI process cannot
            possibly interfere with the core. */
        if (!CreateProcessA(wishbuf, cmdbuf, NULL, NULL, FALSE,
            DETACHED_PROCESS, NULL, NULL, &si, &pi))
        {
            char errbuf[MAXPDSTRING];
            socket_strerror(GetLastError(), errbuf, sizeof(errbuf));
            fprintf(stderr, "could not start %s: %s\n", wishbuf, errbuf);
            return (1);
        }
#endif /* NOT _WIN32 */
        if (sys_verbose)
            fprintf(stderr, "Waiting for connection request... \n");
        if (listen(sockfd, 5) < 0)
        {
            sys_sockerror("listen");
            sys_closesocket(sockfd);
            return (1);
        }

        INTER->i_guisock = accept(sockfd, 0, 0);

        sys_closesocket(sockfd);

        if (INTER->i_guisock < 0)
        {
            sys_sockerror("accept");
            return (1);
        }
        if (sys_verbose)
            fprintf(stderr, "... connected\n");
        INTER->i_guihead = INTER->i_guitail = 0;
    }

    INTER->i_socketreceiver = socketreceiver_new(0, 0, 0, 0);
    sys_addpollfn(INTER->i_guisock,
        (t_fdpollfn)socketreceiver_read,
            INTER->i_socketreceiver);

            /* here is where we start the pinging. */
#if PD_WATCHDOG
    if (sys_hipriority)
    pdgui_ping_watchdog();
#endif
    sys_get_audio_apis(apibuf);
    sys_get_midi_apis(apibuf2);

    sys_gui_preferences();     /* tell GUI about path and startup flags */

        /* ... and about font, media APIS, etc */
    sys_vgui("pdtk_pd_startup %d %d %d {%s} %s %s {%s} %s\n",
             PD_MAJOR_VERSION, PD_MINOR_VERSION,
             PD_BUGFIX_VERSION, PD_TEST_VERSION,
             apibuf, apibuf2,
             pdgui_strnescape(quotebuf, MAXPDSTRING, sys_font, 0),
             sys_fontweight);

    sys_init_deken();

    {
        t_audiosettings as;
        sys_get_audio_settings(&as);
        sys_vgui("set pd_whichapi %d\n", as.a_api);

        pdgui_update_dsp_state(THISGUI->i_dspstate);
    }

    return (0);
    return 0;
}

void pdgui_textwindow_clear(void *owner)
{
    post("clearing");
    pdgui_vmess("pdtk_textwindow_clear", "^", owner);
}

void pdgui_textwindow_append(void *owner, const char *text_utf8)
{
    pdgui_vmess("pdtk_textwindow_append", "^s", owner, text_utf8);
}

void pdgui_textwindow_append_atoms(void *owner, int argc, t_atom *argv)
{
    pdgui_vmess("pdtk_textwindow_appendatoms", "^A", owner, argc, argv);
}

void pdgui_textwindow_set_dirty(void *owner, int dirty)
{
    pdgui_vmess("pdtk_textwindow_setdirty", "^i", owner, dirty);
}

void pdgui_textwindow_open(void *owner, const char *geometry, const char *title, int fontsize)
{
    pdgui_vmess("pdtk_textwindow_open", "^r si", owner, geometry, title, fontsize);
}

void pdgui_textwindow_close(void *owner)
{
    pdgui_vmess("pdtk_textwindow_doclose", "^", owner);
}

void pdgui_textwindow_deiconify(void *owner)
{
    pdgui_vmess("wm", "r^", "deiconify", owner);
}

void pdgui_textwindow_raise(void *owner)
{
    pdgui_vmess("raise", "^", owner);
}

void pdgui_textwindow_focus_widget(const char *widget_path)
{
    pdgui_vmess("focus", "s", widget_path);
}

void pdgui_textwindow_destroy(void *owner)
{
    pdgui_vmess("destroy", "^", owner);
}

void pdgui_window_focus(t_canvas *canvas)
{
    pdgui_vmess("focus", "c", canvas);
}

void pdgui_window_destroy(const char *window_id)
{
    pdgui_vmess("destroy", "s", window_id);
}

void pdgui_canvas_destroy(t_canvas *canvas)
{
    pdgui_vmess("destroy", "^", canvas);
}

void pdgui_canvas_coords4(t_canvas *c, const char *tag, int x1, int y1, int x2, int y2)
{
    pdgui_vmess(0, "crs iiii", c, "coords", tag, x1, y1, x2, y2);
}

void pdgui_canvas_coords2(t_canvas *c, const char *tag, int x, int y)
{
    pdgui_vmess(0, "crs ii", c, "coords", tag, x, y);
}

void pdgui_canvas_itemconfigure_int(t_canvas *c, const char *tag, const char *option, int value)
{
    pdgui_vmess(0, "crs ri", c, "itemconfigure", tag, option, value);
}

void pdgui_canvas_itemconfigure_color(t_canvas *c, const char *tag, const char *option, int color)
{
    pdgui_vmess(0, "crs rk", c, "itemconfigure", tag, option, color);
}

void pdgui_canvas_itemconfigure_font_and_color(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms, const char *color_option, int color)
{
    pdgui_vmess(0, "crs rA rk", c, "itemconfigure", tag, "-font", natoms, fontatoms, color_option, color);
}

void pdgui_canvas_itemconfigure_font(t_canvas *c, const char *tag, int natoms, t_atom *fontatoms)
{
    pdgui_vmess(0, "crs rA", c, "itemconfigure", tag, "-font", natoms, fontatoms);
}

void pdgui_canvas_create_rectangle(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rS", c, "create", "rectangle", x1, y1, x2, y2, "-tags", ntags, tags);
}

void pdgui_canvas_create_rectangle_filled_outline(t_canvas *c, int x1, int y1, int x2, int y2, int fill, int outline, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rS rk rk", c, "create", "rectangle", x1, y1, x2, y2,
        "-tags", ntags, tags,
        "-fill", fill,
        "-outline", outline);
}

void pdgui_canvas_create_oval(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rS", c, "create", "oval", x1, y1, x2, y2, "-tags", ntags, tags);
}

void pdgui_canvas_create_text(t_canvas *c, int x, int y, const char *anchor, int ntags, char **tags)
{
    pdgui_vmess(0, "crr ii rs rS", c, "create", "text", x, y, "-anchor", anchor, "-tags", ntags, tags);
}

void pdgui_canvas_delete(t_canvas *c, const char *tag)
{
    pdgui_vmess(0, "crs", c, "delete", tag);
}

void pdgui_canvas_move(t_canvas *c, const char *tag, int dx, int dy)
{
    pdgui_vmess(0, "crs ii", c, "move", tag, dx, dy);
}

void pdgui_canvas_lower(t_canvas *c, const char *tag, const char *below)
{
    pdgui_vmess(0, "crss", c, "lower", tag, below);
}

void pdgui_canvas_raise(t_canvas *c, const char *tag, const char *above)
{
    pdgui_vmess(0, "crss", c, "raise", tag, above);
}

void pdgui_canvas_raise_tag(t_canvas *c, const char *tag)
{
    pdgui_vmess(0, "crr", c, "raise", tag);
}

void pdgui_dialog_audio_set_configuration(int ndevI, const char **devicesI, int nusedI, const t_float *usedI, int nchI, const t_float *chI,
    int ndevO, const char **devicesO, int nusedO, const t_float *usedO, int nchO, const t_float *chO,
    const char *srate, const char *blocksize, int advance, const char *callback, int canmulti)
{
    pdgui_vmess("::dialog_audio::set_configuration", "SFF SFF ssi si",
        ndevI, devicesI, nusedI, usedI, nchI, chI,
        ndevO, devicesO, nusedO, usedO, nchO, chO,
        srate, blocksize, advance,
        callback, canmulti);
}

void pdgui_dialog_audio_refresh_ui(void)
{
    pdgui_vmess("::dialog_audio::refresh_ui", "");
}

void pdgui_dialog_midi_set_configuration(int api, int ndevI, const char **devicesI, int nusedI, const t_float *usedI,
    int ndevO, const char **devicesO, int nusedO, const t_float *usedO)
{
    pdgui_vmess("::dialog_midi::set_configuration", "i SF SF",
        api,
        ndevI, devicesI, nusedI, usedI,
        ndevO, devicesO, nusedO, usedO);
}

void pdgui_plugin_dispatch(int argc, t_atom *argv)
{
    pdgui_vmess("pdtk_plugin_dispatch", "a", argc, argv);
}

void pdgui_menus_update_window_menu(void)
{
    pdgui_vmess("::pd_menus::update_window_menu", 0);
}

void pdgui_canvas_reflecttitle(t_canvas *x, const char *dir, const char *name, const char *suffix, int dirty)
{
    pdgui_vmess("pdtk_canvas_reflecttitle", "^ sss i", x, dir, name, suffix, dirty);
}

void pdgui_canvas_create_line(t_canvas *c, int x1, int y1, int x2, int y2, int width, int color, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii ri rk rS", c, "create", "line",
        x1, y1, x2, y2,
        "-width", width,
        "-fill", color,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_width(t_canvas *c, int x1, int y1, int x2, int y2, int width, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii ri rS", c, "create", "line",
        x1, y1, x2, y2,
        "-width", width,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_basic(t_canvas *c, int x1, int y1, int x2, int y2, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rS", c, "create", "line",
        x1, y1, x2, y2,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_fill(t_canvas *c, int x1, int y1, int x2, int y2, int color, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rk rS", c, "create", "line",
        x1, y1, x2, y2,
        "-fill", color,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_gop(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int color, int width, const char *capstyle, const char *tag)
{
    pdgui_vmess(0, "crr iiiiiiiiii rk ri rr rr", c, "create", "line",
        x1, y1, x2, y2, x3, y3, x4, y4, x5, y5,
        "-fill", color,
        "-width", width,
        "-capstyle", capstyle,
        "-tags", tag);
}

void pdgui_canvas_delete_all(t_canvas *c)
{
    pdgui_vmess(0, "crs", c, "delete", "all");
}

void pdgui_canvas_getscroll(t_canvas *c)
{
    pdgui_vmess("pdtk_canvas_getscroll", "c", c);
}

void pdgui_pdwindow_busyrelease(void)
{
    pdgui_vmess("::pdwindow::busyrelease", 0);
}

void pdgui_undomenu(t_canvas *c, const char *undo_action, const char *redo_action)
{
    if (c)
        pdgui_vmess("pdtk_undomenu", "^ ss", c, undo_action, redo_action);
    else
        pdgui_vmess("pdtk_undomenu", "rss", "nobody", undo_action, redo_action);
}

void pdgui_canvas_create_polygon_opts(t_canvas *c, int width, int fill, int outline, int smooth, int ntags, char **tags)
{
    pdgui_vmess(0, "crr ri rk rk ri rS", c, "create", "polygon",
        "-width", width,
        "-fill", fill,
        "-outline", outline,
        "-smooth", smooth,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_smooth(t_canvas *c, int x1, int y1, int x2, int y2, double width, int color, int smooth, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rf rk ri rS", c, "create", "line",
        x1, y1, x2, y2,
        "-width", width,
        "-fill", color,
        "-smooth", smooth,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_rectangle_full(t_canvas *c, int x1, int y1, int x2, int y2, int fill, double width, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiii rk rf rS", c, "create", "rectangle",
        x1, y1, x2, y2,
        "-fill", fill,
        "-width", width,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_polygon_rect(t_canvas *c, int x1, int y1, int x2, int y2, int width, const char *fill, const char *joinstyle, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiiiiiiiii ri rr rr rS", c, "create", "polygon",
        x1, y1, x1, y2, x2, y2, x2, y1, x1, y1,
        "-width", width,
        "-fill", fill,
        "-joinstyle", joinstyle,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_poly(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, const char *capstyle, int color, int ntags, char **tags)
{
    pdgui_vmess(0, "crr iiiiiiiiii ri rr rk rS", c, "create", "line",
        x1, y1, x2, y2, x3, y3, x4, y4, x5, y5,
        "-width", width,
        "-capstyle", capstyle,
        "-fill", color,
        "-tags", ntags, tags);
}

void pdgui_canvas_create_line_poly_tag(t_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5, int y5, int width, int color, const char *tag)
{
    pdgui_vmess(0, "crr iiiiiiiiii ri rk rs", c, "create", "line",
        x1, y1, x2, y2, x3, y3, x4, y4, x5, y5,
        "-width", width,
        "-fill", color,
        "-tags", tag);
}

void pdgui_canvas_create_line_coords_cap(t_canvas *c, int ncoords, const int *coords, int width, int color, const char *capstyle, int ntags, char **tags)
{
    switch (ncoords) {
    case 10:
        pdgui_vmess(0, "crr iiiiiiiiii ri rk rr rS", c, "create", "line",
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5], coords[6], coords[7], coords[8], coords[9],
            "-width", width,
            "-fill", color,
            "-capstyle", capstyle,
            "-tags", ntags, tags);
        break;
    case 12:
        pdgui_vmess(0, "crr iiiiiiiiiiii ri rk rr rS", c, "create", "line",
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11],
            "-width", width,
            "-fill", color,
            "-capstyle", capstyle,
            "-tags", ntags, tags);
        break;
    case 14:
        pdgui_vmess(0, "crr iiiiiiiiiiiiii ri rk rr rS", c, "create", "line",
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11], coords[12], coords[13],
            "-width", width,
            "-fill", color,
            "-capstyle", capstyle,
            "-tags", ntags, tags);
        break;
    default:
        break;
    }
}

void pdgui_canvas_create_rectangle_tag(t_canvas *c, int x1, int y1, int x2, int y2, const char *tag)
{
    pdgui_vmess(0, "crr iiii rs", c, "create", "rectangle",
        x1, y1, x2, y2,
        "-tags", tag);
}

void pdgui_canvas_create_polygon_tags(t_canvas *c, int x, int y, int ntags, char **tags)
{
    pdgui_vmess(0, "crr ii rS", c, "create", "polygon",
        x, y,
        "-tags", ntags, tags);
}

void pdgui_canvas_coords_floatwords(t_canvas *c, const char *tag, int npoints2, t_float *coords)
{
    pdgui_vmess(0, "crs w", c, "coords", tag, npoints2, coords);
}

void pdgui_canvas_coords_intlist(t_canvas *c, const char *tag, int ncoords, const int *coords)
{
    switch (ncoords) {
    case 2:
        pdgui_vmess(0, "crs ii", c, "coords", tag, coords[0], coords[1]);
        break;
    case 4:
        pdgui_vmess(0, "crs iiii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3]);
        break;
    case 6:
        pdgui_vmess(0, "crs  ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5]);
        break;
    case 8:
        pdgui_vmess(0, "crs  ii ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3],
            coords[4], coords[5], coords[6], coords[7]);
        break;
    case 10:
        pdgui_vmess(0, "crs  ii ii ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3],
            coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9]);
        break;
    case 12:
        pdgui_vmess(0, "crs  ii ii ii ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3],
            coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11]);
        break;
    case 14:
        pdgui_vmess(0, "crs  ii ii ii ii ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3],
            coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11],
            coords[12], coords[13]);
        break;
    case 16:
        pdgui_vmess(0, "crs  ii ii ii ii ii ii ii ii", c, "coords", tag,
            coords[0], coords[1], coords[2], coords[3],
            coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11],
            coords[12], coords[13], coords[14], coords[15]);
        break;
    default:
        break;
    }
}

void pdgui_canvas_itemconfigure_fill_outline(t_canvas *c, const char *tag, int fill, int outline)
{
    pdgui_vmess(0, "crs rk rk", c, "itemconfigure", tag, "-fill", fill, "-outline", outline);
}

void pdgui_canvas_itemconfigure_fill(t_canvas *c, const char *tag, int fill)
{
    pdgui_vmess(0, "crs rk", c, "itemconfigure", tag, "-fill", fill);
}

void pdgui_canvas_itemconfigure_width_fill(t_canvas *c, const char *tag, int width, int fill)
{
    pdgui_vmess(0, "crs ri rk", c, "itemconfigure", tag,
        "-width", width,
        "-fill", fill);
}

void pdgui_canvas_itemconfigure_width_fill_outline(t_canvas *c, const char *tag, int width, int fill, int outline)
{
    pdgui_vmess(0, "crs ri rk rk", c, "itemconfigure", tag,
        "-width", width,
        "-fill", fill,
        "-outline", outline);
}

void pdgui_canvas_itemconfigure_text_font_color(t_canvas *c, const char *tag, const char *text, int natoms, t_atom *fontatoms, int color)
{
    pdgui_vmess(0, "crs rs rA rk", c, "itemconfigure", tag,
        "-text", text,
        "-font", natoms, fontatoms,
        "-fill", color);
}

void pdgui_canvas_itemconfigure_fill_text(t_canvas *c, const char *tag, int fill, const char *text)
{
    pdgui_vmess(0, "crs rk rs", c, "itemconfigure", tag,
        "-fill", fill,
        "-text", text);
}

void pdgui_canvas_itemconfigure_text(t_canvas *c, const char *tag, const char *text)
{
    pdgui_vmess(0, "crs rs", c, "itemconfigure", tag,
        "-text", text);
}

void pdgui_canvas_create_text_full(t_canvas *c, int x, int y, const char *anchor, int fill, const char *text, int natoms, t_atom *fontatoms, int ntags, char **tags)
{
    pdgui_vmess(0, "crr ii rs rk rs rA rS", c, "create", "text",
        x, y,
        "-anchor", anchor,
        "-fill", fill,
        "-text", text,
        "-font", natoms, fontatoms,
        "-tags", ntags, tags);
}

void pdgui_canvas_itemconfigure_width(t_canvas *c, const char *tag, int width)
{
    pdgui_vmess(0, "crs ri", c, "itemconfigure", tag, "-width", width);
}

void pdgui_canvas_itemconfigure_dash(t_canvas *c, const char *tag, const char *dashspec)
{
    pdgui_vmess(0, "crs rr", c, "itemconfigure", tag, "-dash", dashspec);
}

void pdgui_canvas_create_line_dashed(t_canvas *c, int ncoords, const int *coords, double width, int color, const char *capstyle, const char *dashspec, int ntags, char **tags)
{
    /* ncoords must be even (pairs). Up to 12 pairs supported by this signature. */
    /* To keep the signature simple, require coords length via ncoords and pass pointer. */
    switch (ncoords) {
    case 10:
        pdgui_vmess(0, "crr iiiiiiiiii rr rf rk rr rS", c, "create", "line",
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5], coords[6], coords[7], coords[8], coords[9],
            "-dash", dashspec,
            "-width", width,
            "-fill", color,
            "-capstyle", capstyle,
            "-tags", ntags, tags);
        break;
    case 14:
        pdgui_vmess(0, "crr iiiiiiiiiiiiii rr rf rk rr rS", c, "create", "line",
            coords[0], coords[1], coords[2], coords[3], coords[4], coords[5], coords[6], coords[7],
            coords[8], coords[9], coords[10], coords[11], coords[12], coords[13],
            "-dash", dashspec,
            "-width", width,
            "-fill", color,
            "-capstyle", capstyle,
            "-tags", ntags, tags);
        break;
    default:
        /* fallback: no-op for unsupported lengths */
        break;
    }
}

void pdgui_text_new(t_canvas *c, int ntags, char **tags, int x, int y, const char *text, int fontsize, int color)
{
    pdgui_vmess("pdtk_text_new", "c S ii s i k",
        c,
        ntags, tags,
        x, y,
        text,
        fontsize,
        color);
}

void pdgui_text_new_dbl(t_canvas *c, int ntags, char **tags, double x, double y, const char *text, int fontsize, int color)
{
    pdgui_vmess("pdtk_text_new", "cS ff s ik",
        c,
        ntags, tags,
        x, y,
        text,
        fontsize,
        color);
}

void pdgui_text_set(t_canvas *c, const char *tag, const char *text)
{
    pdgui_vmess("pdtk_text_set", "cs s", c, tag, text);
}

void pdgui_text_select_from(t_canvas *c, const char *tag, int index)
{
    pdgui_vmess(0, "crr si", c, "select", "from", tag, index);
}

void pdgui_text_select_to(t_canvas *c, const char *tag, int index)
{
    pdgui_vmess(0, "crr si", c, "select", "to", tag, index);
}

void pdgui_text_select_clear(t_canvas *c)
{
    pdgui_vmess(0, "crr", c, "select", "clear");
}

void pdgui_text_focus(t_canvas *c, const char *tag)
{
    pdgui_vmess(0, "crs", c, "focus", tag ? tag : "");
}

void pdgui_text_focus_none(t_canvas *c)
{
    pdgui_vmess(0, "crs", c, "focus", "");
}

void pdgui_text_icursor(t_canvas *c, const char *tag, int index)
{
    pdgui_vmess(0, "cr si", c, "icursor", tag, index);
}

void pdgui_text_editing(t_canvas *c, const char *tag, int on)
{
    pdgui_vmess("pdtk_text_editing", "^si", c, tag, on);
}

void pdgui_pd_audio_state(int on)
{
    pdgui_vmess("pdtk_pd_audio", "r", on ? "on" : "off");
}

void pdgui_pdwindow_add_missingobject(void *owner, const char *symname)
{
    pdgui_vmess("::pdwindow::add_missingobject", "os", owner, symname);
}

void pdgui_dialog_preferences_create(void)
{
    pdgui_vmess("::dialog_preferences::create", "");
}

void pdgui_canvas_raise_window(t_canvas *canvas)
{
    pdgui_vmess("pdtk_canvas_raise", "^", canvas);
}

void pdgui_canvas_new(t_canvas *canvas, int width, int height, const char *winpos, int edit)
{
    pdgui_vmess("pdtk_canvas_new", "^ ii si", canvas, width, height, winpos, edit);
}

void pdgui_canvas_new_color(t_canvas *canvas, int width, int height, const char *winpos, int edit, int bgcolor, int fgcolor)
{
    pdgui_vmess("pdtk_canvas_new", "^ ii si kk", canvas, width, height, winpos, edit, bgcolor, fgcolor);
}

void pdgui_canvas_setparents(t_canvas *canvas, unsigned int nparents, t_canvas **parents)
{
    pdgui_vmess("pdtk_canvas_setparents", "^C", canvas, nparents, parents);
}

void pdgui_canvas_menuclose(t_canvas *canvas, t_symbol *winsym, int natoms, t_atom *atoms)
{
    pdgui_vmess("pdtk_canvas_menuclose", "^m", canvas, winsym, natoms, atoms);
}

void pdgui_canvas_popup(t_canvas *canvas, int xpos, int ypos, int canprop, int canopen)
{
    pdgui_vmess("pdtk_canvas_popup", "^ ii ii", canvas, xpos, ypos, canprop, canopen);
}

void pdgui_canvas_cords_to_foreground(t_canvas *canvas, int on)
{
    pdgui_vmess("::pdtk_canvas::cords_to_foreground", "ci", canvas, on);
}

void pdgui_canvas_configure_cursor(t_canvas *canvas, const char *cursor)
{
    pdgui_vmess(0, "^r rr", canvas, "configure", "-cursor", cursor);
}

void pdgui_canvas_postscript_file(t_canvas *canvas, const char *filename)
{
    pdgui_vmess(0, "cr rs", canvas, "postscript", "-file", filename);
}

void pdgui_canvas_showfindresult(t_canvas *canvas, int found, int findindex, int myindex)
{
    pdgui_vmess("pdtk_showfindresult", "^ iii", canvas, found, findindex, myindex);
}

void pdgui_canvas_setmouse(t_canvas *canvas, int hotspot, int ypos)
{
    pdgui_vmess("::pdtk_canvas::setmouse", "cii", canvas, hotspot, ypos);
}

void pdgui_canvas_saveas(t_canvas *canvas, const char *name, const char *dir, int destroy)
{
    pdgui_vmess("pdtk_canvas_saveas", "^ ss i", canvas, name, dir, destroy);
}

void pdgui_openpanel(const char *label, const char *path, int mode, t_canvas *canvas)
{
    pdgui_vmess("pdtk_openpanel", "ssic", label, path, mode, canvas);
}

void pdgui_savepanel(const char *label, const char *path, t_canvas *canvas)
{
    pdgui_vmess("pdtk_savepanel", "ssc", label, path, canvas);
}

void pdgui_menu_openfile(const char *path)
{
    pdgui_vmess("::pd_menucommands::menu_openfile", "s", path);
}

void pdgui_array_listview_setpage(const char *name, int page, int maxpage, int pagesize)
{
    pdgui_vmess("::dialog_array::listview_setpage", "s iii", name, page, maxpage, pagesize);
}

void pdgui_array_listview_setdata(const char *name, int offset, int length, void *data)
{
    pdgui_vmess("::dialog_array::listview_setdata", "siw", name, offset, length, data);
}

void pdgui_array_listview_focus(const char *name, int top_item)
{
    pdgui_vmess("::dialog_array::listview_focus", "si", name, top_item);
}

void pdgui_array_listview_close(const char *name)
{
    pdgui_vmess("pdtk_array_listview_closeWindow", "s", name);
}

void pdgui_array_listview_fillpage(const char *name)
{
    pdgui_vmess("pdtk_array_listview_fillpage", "s", name);
}

void pdgui_dialog_path_set_paths(unsigned int nsearch, const char **search, unsigned int ntemp, const char **temp,
    unsigned int nstatic, const char **staticpath)
{
    pdgui_vmess("::dialog_path::set_paths", "SSS",
        nsearch, search,
        ntemp, temp,
        nstatic, staticpath);
}

void pdgui_dialog_startup_set_libraries(unsigned int nlibs, const char **libs)
{
    pdgui_vmess("::dialog_startup::set_libraries", "S", nlibs, libs);
}

void pdgui_dialog_startup_set_flags(const char *flags)
{
    pdgui_vmess("::dialog_startup::set_flags", "s", flags ? flags : "");
}

void pdgui_update_audio_api(int api)
{
    pdgui_vmess("set", "ri", "pd_whichapi", api);
}

void pdgui_update_midi_api(int api)
{
    pdgui_vmess("set", "ri", "pd_whichmidiapi", api);
}

void pdgui_update_dsp_state(int on)
{
    pdgui_vmess("pdtk_pd_dsp", "s", on ? "ON" : "OFF");
}

void pdgui_update_dio_state(int on)
{
    pdgui_vmess("pdtk_pd_dio", "i", on);
}

void pdgui_ping_watchdog(void)
{
    pdgui_vmess("pdtk_watchdog", "");
}

void pdgui_ping(void)
{
    pdgui_vmess("pdtk_ping", "");
}

void pdgui_deken_set_platform(const char *os, const char *cpu, double ptrsize_bits, double float_bits)
{
    pdgui_vmess("::deken::set_platform", "ssff", os, cpu, ptrsize_bits, float_bits);
}

void pdgui_dialog_canvas_set_text(const char *text)
{
    pdgui_vmess("::dialog_canvas::set_text", "s", text ? text : "");
}

void pdgui_pd_texteditor(int size, const char *buf)
{
    pdgui_vmess("pdtk_pd_texteditor", "p", size, buf);
}

void pdgui_gui_raise(void *owner, const char *what)
{
    pdgui_vmess("gui_raise", "or", owner, what);
}

void pdgui_gui_lower(void *owner, const char *what)
{
    pdgui_vmess("gui_lower", "or", owner, what);
}

void pdgui_check_canvas(t_canvas *canvas, unsigned int nmsg, const char **msg, t_symbol *backsym, unsigned int nbackmsg, t_atom *backmsg, const char *default_choice)
{
    pdgui_vmess("pdtk_check", "^ Sms", canvas, nmsg, msg, backsym, nbackmsg, backmsg, default_choice);
}

void pdgui_check(const char *receiver, unsigned int nmsg, const char **msg, const char *question, const char *default_choice)
{
    pdgui_vmess("pdtk_check", "r Sss", receiver, nmsg, msg, question, default_choice);
}

void pdgui_canvas_editmode(t_canvas *canvas, int editmode)
{
    pdgui_vmess("pdtk_canvas_editmode", "^i", canvas, editmode);
}

void pdgui_pastetext(t_canvas *canvas)
{
    pdgui_vmess("pdtk_pastetext", "^", canvas);
}

void pdgui_pdwindow_post(const char *msg)
{
    pdgui_vmess("::pdwindow::post", "s", msg ? msg : "");
}

void pdgui_pdwindow_logpost(void *owner, int level, const char *msg)
{
    pdgui_vmess("::pdwindow::logpost", "ois", owner, level, msg ? msg : "");
}

void pdgui_clipboard_clear(void)
{
    pdgui_vmess("clipboard", "r", "clear");
}

void pdgui_clipboard_append(int size, const char *buf)
{
    pdgui_vmess("clipboard", "rp", "append", size, buf);
}
