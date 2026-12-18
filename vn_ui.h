/* VARIATION UI (LIBRARY) */
/*     MADE BY @hanilr    */
#ifndef _VN_UI_H
#define _VN_UI_H

#include <stdbool.h>

/* ASCII ESCAPE SEQUENCE RESET CODE */
#define vn_text_reset "\033[0m" /* Use after escape sequences. */

/* ASCII ESCAPE SEQUENCE TEXT STYLES */
#define vn_text_bold "\033[1m"          /* Bold text. */
#define vn_text_italic "\033[3m"        /* Italic text. */
#define vn_text_underline "\033[4m"     /* Text with underline. */
#define vn_text_blink "\033[5m"         /* Blinker text. */
#define vn_text_strikethrough "\033[9m" /* Text with strikethrough. */
#define vn_text_inverse "\033[7m"       /* Inverse color. */
#define vn_text_rapid_blink "\033[6m"   /* Rapid blink text. */

/* ASCII ESCAPE SEQUENCE UTILITY CODES */
#define vn_clear_screen "\033[2J\033[H" /* Screen clear. */
#define vn_cursor_visible "\033[?25h"   /* Visible cursor. */
#define vn_cursor_invisible "\033[?25l" /* Invisible cursor. */

// Cross-platform 'wait' function
#ifdef _WIN32
#include <windows.h>
#define vn_wait(x) Sleep((x) * 1000)
#else
#include <unistd.h>
#define vn_wait(x) sleep(x)
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

/* VARIATION TEXT ATTRIBUTE STRUCT */
/* ------------------------------- */
/* You should use 'vn_color' with 'strcpy' function. */
/* [!] 'vn_color' function need to be free after use [!] */
typedef struct {
  char color_fg[24];
  char color_bg[24];
  char text_style[24];
} VN_UI_TEXT;

/* VARIATION ESCAPE SEQUENCE PRINTER */
void vn_printizer(char *text, char *color_fg, char *color_bg,
                  char *text_style); /* Variation print linker. */

/* VARIATION ESCAPE SEQUENCE CODISER */
void vn_codizer(char *code); /* Variation code linker. */

void vn_gotoxy(int pos_x, int pos_y); /* Variation cursor position manipulation. */

/* VARIATION COLORIZER */
char *vn_colorizer(char *color, char base); /* Variation color linker. */

/* Variation Print: Escape sequence printizer linker. */
/* -------------------------------------------------- */
/* 'text': Context of print.                          */
/* 'color_fg': Foreground color.                      */
/* 'color_bg': Background color.                      */
/* 'text_style': Text attribute.                      */
#define vn_printf(text, color_fg, color_bg, text_style)                                            \
  (vn_printizer(text, color_fg, color_bg, text_style))

/* Variation Print: Escape sequence printizer linker. */
/* -------------------------------------------------- */
/* 'text': Context of print.                          */
/* 'vnt': VN_UI_TEXT struct dependency text attribute.*/
#define vn_print(text, vnt) (vn_printizer(text, vnt.color_fg, vnt.color_bg, vnt.text_style))

/* Variation Code: Escape sequence codizer linker.            */
/* ---------------------------------------------------------- */
/* 'screen:clear': Clear the screen.                          */
/* 'screen:enable_sync_output': Enable synchronized output.   */
/* 'screen:disable_sync_output': Disable synchronized output. */
/* 'screen:save': Save screen.                                */
/* 'screen:restore': Restore screen.                          */
/* 'cursor:visible': Cursor visiblity true.                   */
/* 'cursor:invisible': Cursor visiblity false.                */
/* 'cursor:save': Save cursor position.                       */
/* 'cursor:restore': Restore cursor position.                 */
#define vn_code(code) (vn_codizer(code))

/* Variation Color: Escape sequence colorizer linker. */
/* -------------------------------------------------- */
/* 'color': "#a1b2c3" for HEX or "001 024 200" for RGB */
/* Foreground: (base = 'f'), Background: (base = 'b') */
/* [!] Need to free after using. [!] */
#define vn_color(color, base) (vn_colorizer(color, base))

// Null-terminated string
typedef struct vn_str {
  char *data;
  int len;

} vn_str;

/* FRAME ATTRIBUTES */
typedef struct VN_UI_FRAME {
  VN_UI_TEXT attr;
  char vertical_symbol;
  char horizontal_symbol;

} VN_UI_FRAME;

/* LAYOUT OPTIONS                                                              */
/* Where a widget is anchored inside its parent's content area.                */
/* LAYOUT_NONE: do not place automatically, 'abs_pos' is used as is.           */
typedef enum VN_UI_LAYOUT {
  LAYOUT_CENTER = 0,
  LAYOUT_BOTTOM_RIGHT,
  LAYOUT_BOTTOM_LEFT,
  LAYOUT_TOP_RIGHT,
  LAYOUT_TOP_LEFT,
  LAYOUT_NONE,

} VN_UI_LAYOUT;

/* VARIATION USER INTERFACE WIDGET STRUCTURE                                   */
/* ------------------------------------------------------------------------- */
/* Every custom widget embeds this struct as its FIRST member:                 */
/*   typedef struct { VN_UI_WIDGET base; ...own fields... } MY_WIDGET;         */
/*                                                                             */
/* Position model (1-based terminal cells, like vn_gotoxy):                    */
/*   anchor  = corner/center of parent's content area chosen by 'layout'       */
/*   abs_pos = anchor + rel_pos        (computed by vn_widget_resolve)         */
/* 'rel_pos' is the user input (offset from the anchor), 'abs_pos' is output.  */
/* Doubles are rounded to a cell only at draw time (see VN_X / VN_Y).          */
typedef struct VN_UI_WIDGET VN_UI_WIDGET;
struct VN_UI_WIDGET {
  VN_UI_LAYOUT layout;     /* Anchor inside the parent. */
  VN_UI_TEXT default_attr; /* Default colors/style: background fill and text. */
  VN_UI_WIDGET *parent;    /* NULL = the terminal is the parent. */

  VN_UI_FRAME frame; /* Used only if 'has_frame'. The frame takes 1 cell on every side, */
  bool has_frame;    /* the content area (vn_widget_area) shrinks accordingly.          */

  int abs_pos[2]; /* Resolved absolute position: [0] = x, [1] = y. */
  int rel_pos[2]; /* Offset from the layout anchor: [0] = x, [1] = y. */

  int width;  /* Widget's width (with frame). */
  int height; /* Widget's height (with frame). */
};

/* WIDGET AT A FIXED POSITION (LAYOUT_NONE, NO PARENT, NO FRAME) */
VN_UI_WIDGET vn_widget_rect(int pos_x, int pos_y, int width, int height);

/* GET TERMNAL HEIGHT AND WIDTH */
VN_UI_WIDGET get_console_attribute();

/* CONTENT AREA OF A WIDGET (without frame, already resolved coordinates) */
VN_UI_WIDGET vn_widget_area(const VN_UI_WIDGET *w);

/* COMPUTE 'abs_pos' FROM PARENT + 'layout' + 'rel_pos' (parents are resolved first) */
void vn_widget_resolve(VN_UI_WIDGET *w);

/* RESOLVE + FILL BACKGROUND WITH 'default_attr' + DRAW FRAME.                 */
/* Returns the content area: draw your own things inside it. This is the       */
/* only call a custom widget needs to do the common work.                      */
VN_UI_WIDGET vn_widget_begin(VN_UI_WIDGET *w);

/* DRAW A LINE AS HORIZONTAL OR VERTICAL */
void vn_line(char symbol, char *format, VN_UI_TEXT vnt, VN_UI_WIDGET vnw);

/* SET BACKGROUND SIZE AND A COLOR */
void vn_bg(char symbol, VN_UI_TEXT vnt, VN_UI_WIDGET vnw);

/* SET A FRAME AND A COLOR */
void vn_frame(char vertical_symbol, char horizontal_symbol, VN_UI_TEXT vnt, VN_UI_WIDGET vnw);

#define vn_framev2(frame, vnw)                                                                     \
  vn_frame((frame).vertical_symbol, (frame).horizontal_symbol, (frame).attr, (vnw))

/* MAKE A LABEL WITH CHANGABLE SIZE, COLOR AND TEXT */
void vn_label(char *text, VN_UI_TEXT vnt, VN_UI_WIDGET vnw);

/* MAKE A PROGRESS BAR WITH CHANGABLE SIZE AND COLOR */
void vn_progress(int value, char frame, char complete, char incomplete, VN_UI_TEXT vnt,
                 VN_UI_WIDGET vnw);

/* POP-UP/NOTIFICATION SCREEN */
void vn_notif(char *title, char *text, char frame_vertical, char frame_horizontal,
              VN_UI_TEXT vnt_frame, VN_UI_TEXT vnt_title, VN_UI_TEXT vnt_text, VN_UI_WIDGET vnw);

#define vn_notifv2(title, text, frame, vnt_title, vnt_text, vnw)                                   \
  vn_notif((title), (text), (frame).vertical_symbol, (frame).horizontal_symbol, (frame).attr,      \
           (vnt_title), (vnt_text), (vnw))

/* GET AREA INSIDE WIDGET (always 1 cell border, regardless of has_frame) */
VN_UI_WIDGET vn_inner(VN_UI_WIDGET w);

/* APPLY LAYOUT TO WIDGET (compat wrapper: sets parent and resolves) */
void vn_layout(VN_UI_WIDGET *widget, VN_UI_WIDGET *parent, VN_UI_LAYOUT layout);

/* LIST WIDGET  */
/*
 ^  +----------------+
|  |1               |
h  |2               |
|  |3.              |
|  |...             |
⌄  +----------------+

   <--------w-------->
 */
typedef struct VN_UI_LIST {
  VN_UI_WIDGET base;

  vn_str *items;
  int len;

  int offset;

  VN_UI_TEXT current_text_attr;
  int current_item;

  // Optional:
  bool allow_multiple_selection;
  bool *selected_items; // Same len as items
  VN_UI_TEXT selected_text_attr;

  bool show_help;
  char *help_msg;

} VN_UI_LIST;

/* DRAW LIST */
void vn_list_draw(VN_UI_LIST *l);

#endif /* SUMMARY SECTION */

#ifdef VN_UI_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <sys/ioctl.h>
#endif

/* 'vn_print' LINKER */
void vn_printizer(char *text, char *color_fg, char *color_bg, char *text_style) {
  printf("%s%s%s", color_fg, color_bg, text_style); /* Text attribute. */
  printf("%s", text);                               /* Context of text. */
  printf("%s", vn_text_reset);                      /* Reset after attribute. */
}

/* 'vn_code' LINKER */
void vn_codizer(char *code) {
  if (!strcmp(code, "screen:clear")) {
    printf("%s", vn_clear_screen);
  } else if (!strcmp(code, "screen:enable_sync_output")) {
    printf("\x1b[?2026h");
  } else if (!strcmp(code, "screen:disable_sync_output")) {
    printf("\x1b[?2026l");
  } else if (!strcmp(code, "screen:save")) {
    printf("\033[?47h");
  } else if (!strcmp(code, "screen:restore")) {
    printf("\033[?47l");
  } else if (!strcmp(code, "screen:flush")) {
    fflush(stdout);
  } else if (!strcmp(code, "cursor:visible")) {
    printf("%s", vn_cursor_visible);
  } else if (!strcmp(code, "cursor:invisible")) {
    printf("%s", vn_cursor_invisible);
  } else if (!strcmp(code, "cursor:save")) {
    printf("\033[s");
  } else if (!strcmp(code, "cursor:restore")) {
    printf("\033[u");
  } else {
    fprintf(stderr, "VN_CODE: There is no code found!\n");
  }
}

/* GO TO POSITION X AND POSITION Y */
void vn_gotoxy(int pos_x, int pos_y) { printf("\033[%d;%dH", pos_y, pos_x); }

/* 'vn_color' LINKER */
char *vn_colorizer(char *color, char base) {
  if (strlen(color) == 7 || strlen(color) == 9) {
    int red, green, blue;
    char *rgb = (char *)malloc(32);

    if (rgb == NULL) {
      fprintf(stderr, "VN_COLOR: Memory allocation failed!\n");
      return NULL;
    }

    if (color[0] == '#' && strlen(color) == 7) { /* Hexadecimal color code */
      char red_str[3] = {color[1], color[2], '\0'};
      char green_str[3] = {color[3], color[4], '\0'};
      char blue_str[3] = {color[5], color[6], '\0'};

      red = (int)strtol(red_str, NULL, 16);
      green = (int)strtol(green_str, NULL, 16);
      blue = (int)strtol(blue_str, NULL, 16);
    } else { /* RGB color code */
      int rgb_value = (int)strtol(color, NULL, 10);
      red = rgb_value / 1000000;
      green = (rgb_value / 1000) % 1000;
      blue = rgb_value % 1000;
    }

    if (base == 'f') { /* Foreground selected */
      sprintf(rgb, "\033[38;2;%d;%d;%dm", red, green, blue);
    } else if (base == 'b') { /* Background selected */
      sprintf(rgb, "\033[48;2;%d;%d;%dm", red, green, blue);
    } else {
      fprintf(stderr, "VN_COLOR: Wrong base value!\n");
      free(rgb);
      return NULL;
    }
    return rgb;
  }

  fprintf(stderr, "VN_COLOR: Wrong color value!\n");
  return NULL;
} /* [!] Need to free after using. [!] */

/* ------------------------------ WIDGET CORE ------------------------------ */

/* WIDGET AT A FIXED POSITION */
VN_UI_WIDGET vn_widget_rect(int pos_x, int pos_y, int width, int height) {
  VN_UI_WIDGET w;
  memset(&w, 0, sizeof(w));
  w.layout = LAYOUT_NONE;
  w.abs_pos[0] = w.rel_pos[0] = pos_x;
  w.abs_pos[1] = w.rel_pos[1] = pos_y;
  w.width = width;
  w.height = height;

  return w;
}

/* GET TERMNAL HEIGHT AND WIDTH */
VN_UI_WIDGET get_console_attribute() {
#ifdef _WIN32
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

  return vn_widget_rect(1, 1, csbi.srWindow.Right - csbi.srWindow.Left + 1,
                        csbi.srWindow.Bottom - csbi.srWindow.Top + 1);
#else
  struct winsize w;

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1 || w.ws_col == 0 || w.ws_row == 0)
    return vn_widget_rect(1, 1, 80, 24);

  return vn_widget_rect(1, 1, w.ws_col, w.ws_row);
#endif
}

/* CONTENT AREA OF A WIDGET */
VN_UI_WIDGET vn_widget_area(const VN_UI_WIDGET *w) {
  VN_UI_WIDGET a = *w;
  a.parent = (VN_UI_WIDGET *)w;
  a.layout = LAYOUT_NONE;
  a.has_frame = false;
  if (w->has_frame) {
    a.abs_pos[0] += 1;
    a.abs_pos[1] += 1;
    a.width = MAX(w->width - 2, 0);
    a.height = MAX(w->height - 2, 0);
  }
  a.rel_pos[0] = a.rel_pos[1] = 0;

  return a;
}

/* COMPUTE 'abs_pos' */
void vn_widget_resolve(VN_UI_WIDGET *w) {
  if (!w) {
    fprintf(stderr, "vn_widget_resolve: Invalid widget!\n");
    return;
  }

  if (w->layout == LAYOUT_NONE)
    return;

  VN_UI_WIDGET area;
  if (w->parent) {
    vn_widget_resolve(w->parent);
    area = vn_widget_area(w->parent);
  } else
    area = get_console_attribute();

  // A Child cannot be larger than a parent
  w->width = MIN(w->width, area.width);
  w->height = MIN(w->height, area.height);

  int free_x = area.width - w->width;
  int free_y = area.height - w->height;
  int dx = 0, dy = 0;

  switch (w->layout) {
  case LAYOUT_CENTER:
    dx = free_x / 2;
    dy = free_y / 2;
    break;
  case LAYOUT_BOTTOM_RIGHT:
    dx = free_x;
    dy = free_y;
    break;
  case LAYOUT_BOTTOM_LEFT:
    dy = free_y;
    break;
  case LAYOUT_TOP_RIGHT:
    dx = free_x;
    break;
  case LAYOUT_TOP_LEFT:
  case LAYOUT_NONE:
    break;
  }

  w->abs_pos[0] = area.abs_pos[0] + dx + w->rel_pos[0];
  w->abs_pos[1] = area.abs_pos[1] + dy + w->rel_pos[1];
}

/* RESOLVE + BACKGROUND + FRAME, RETURNS CONTENT AREA */
VN_UI_WIDGET vn_widget_begin(VN_UI_WIDGET *w) {
  vn_widget_resolve(w);

  if (w->width > 0 && w->height > 0) {
    vn_bg(' ', w->default_attr, *w);
    if (w->has_frame && w->width >= 2 && w->height >= 2)
      vn_framev2(w->frame, *w);
  }

  VN_UI_WIDGET area = vn_widget_area(w);
  if (w->has_frame && (w->width < 2 || w->height < 2))
    area.width = area.height = 0;
  area.default_attr = w->default_attr;
  return area;
}

/* GET AREA INSIDE WIDGET */
VN_UI_WIDGET vn_inner(VN_UI_WIDGET w) {
  w.abs_pos[0] += 1;
  w.abs_pos[1] += 1;
  w.width = MAX(w.width - 2, 0);
  w.height = MAX(w.height - 2, 0);
  w.layout = LAYOUT_NONE;

  return w;
}

/* APPLY LAYOUT TO WIDGET (compat) */
void vn_layout(VN_UI_WIDGET *widget, VN_UI_WIDGET *parent, VN_UI_LAYOUT layout) {
  if (!widget) {
    fprintf(stderr, "vn_layout: Invalid widget!\n");
    return;
  }

  widget->parent = parent;
  widget->layout = layout;
  vn_widget_resolve(widget);
}

/* ------------------------------ PRIMITIVES ------------------------------- */
/* Primitives draw at the widget's current 'abs_pos' and do not resolve.      */

/* DRAW A LINE AS HORIZONTAL OR VERTICAL */
void vn_line(char symbol, char *format, VN_UI_TEXT vnt, VN_UI_WIDGET vnw) {
  int i = 0;
  bool vertical = !strcmp(format, "vertical");
  printf("%s%s%s", vnt.color_fg, vnt.color_bg, vnt.text_style);

  vn_gotoxy(vnw.abs_pos[0], vnw.abs_pos[1]);
  if (!strcmp(format, "horizontal")) {
    i = vnw.width;
  } else if (vertical) {
    i = vnw.height;
  }

  while (i > 0) {
    printf("%c", symbol);
    i -= 1;
    if (vertical)
      vn_gotoxy(vnw.abs_pos[0], vnw.abs_pos[1] + i);
  }
  printf("%s", vn_text_reset);
}

/* SET BACKGROUND SIZE AND A COLOR */
void vn_bg(char symbol, VN_UI_TEXT vnt, VN_UI_WIDGET vnw) {
  int i = vnw.height;
  while (i > 0) {
    vn_line(symbol, "horizontal", vnt, vnw);
    vnw.abs_pos[1] += 1;
    i -= 1;
  }
}

/* SET A FRAME AND A COLOR */
void vn_frame(char vertical_symbol, char horizontal_symbol, VN_UI_TEXT vnt, VN_UI_WIDGET vnw) {
  VN_UI_WIDGET vnw_copy = vnw;

  vn_line(horizontal_symbol, "horizontal", vnt, vnw_copy); /* Top line. */
  vnw_copy.abs_pos[1] += vnw_copy.height - 1;              /* Vertical position change. */
  vn_line(horizontal_symbol, "horizontal", vnt, vnw_copy); /* Bottom line. */
  vnw_copy.abs_pos[1] -= vnw_copy.height - 1;              /* Vertical position reverse. */

  vn_line(vertical_symbol, "vertical", vnt, vnw_copy); /* Left line. */
  vnw_copy.abs_pos[0] += vnw_copy.width - 1;           /* Horizontal position change. */
  vn_line(vertical_symbol, "vertical", vnt, vnw_copy); /* Right line. */
}

/* MAKE A LABEL WITH CHANGABLE SIZE, COLOR AND TEXT */
void vn_label(char *text, VN_UI_TEXT vnt, VN_UI_WIDGET vnw) {
  const int px = vnw.abs_pos[0], py = vnw.abs_pos[1];
  vn_bg(' ', vnt, vnw);
  vn_gotoxy(px, py);

  if ((int)strlen(text) > vnw.width) { /* IF 'text' LONGER THAN THE 'width' */
    int x = 0, y = 0, z = 0, i = 0;
    printf("%s%s%s", vnt.color_fg, vnt.color_bg,
           vnt.text_style);         /* SET COLOR TO 'fg_color' AND 'bg_color', SET TEXT
                                       STYLE TO 'text_style' */
    while ((int)strlen(text) > x) { /* LOOP TILL 'text' NOT OVER */
      if (z == vnw.width) {         /* IF PRINTED 'text' CHAR REACHED THE 'width' */
        i += 1;
        y += 1;

        int space_pos = 0;
        if (text[x + 1] != ' ' || text[x] != ' ') { /* IF LAST WORD NOT OVER */
          z = x;
          while (1) {             /* LOOP TILL LAST WORD MOVED TO NEXT LINE */
            if (text[z] != ' ') { /* IF 'text' REACHED TO SPACE */
              space_pos += 1;
              z -= 1;
              vn_gotoxy(px + vnw.width - space_pos, py + y - 1); /* GO TO HALF PRINTED WORD */
              printf(" "); /* FILL WITH SPACE HALF PRINTED WORD */
            } else {       /* IF 'text' NOT REACHED TO SPACE */
              x -= space_pos - 1;
              break;
            }
          }
        }

        vn_gotoxy(px, py + y); /* GO TO NEW LINE */
        z = 0;
      }
      if (i == vnw.height) {                                /* IF 'text' RECHED TO 'height' */
        vn_gotoxy(px + vnw.width - 3, py + vnw.height - 1); /* GO TO LAST LINE AND 'width'-3 */
        printf("...");                                      /* FILL WITH '...' */
        break;
      }

      printf("%c", text[x]); /* 'text' PRINT SECTION */
      x += 1;
      z += 1;
    }
    printf("%s", vn_text_reset); /* RESET THE COLOR AND THE TEXT STYLE */
  } else {
    vn_printf(text, vnt.color_fg, vnt.color_bg, vnt.text_style);
  } /* IF 'text' NOT LONGER THAN THE 'width' */
}

/* MAKE A PROGRESS BAR WITH CHANGABLE SIZE AND COLOR */
/* ------------------------------------------------- */
/* 'value' variable has dependency from 'vnw' struct.
If vnw.width has 10 value then 10 is the maximum value.
If 'value' is 5 and 'vnw.width' is 10, then progress bar is %50 completed. */
void vn_progress(int value, char frame, char complete, char incomplete, VN_UI_TEXT vnt,
                 VN_UI_WIDGET vnw) {
  int x = 0, y = 0;
  while (vnw.height > y) {                         /* COLUMN */
    vn_gotoxy(vnw.abs_pos[0], vnw.abs_pos[1] + y); /* GO TO START POSITION */
    printf("%s%s%s%c", vnt.color_fg, vnt.color_bg, vnt.text_style,
           frame);      /* PROGRESS BAR STARTING SYMBOL */
    while (value > x) { /* COMPLETED PROGRESS SECTION */
      printf("%c", complete);
      x += 1;
    }
    while (vnw.width > x) { /* INCOMPLETED PROGRESS SECTION */
      printf("%c", incomplete);
      x += 1;
    }
    printf("%c%s", frame, vn_text_reset); /* RESETTING */
    x = 0;
    y += 1;
  }
}

/* POP-UP/NOTIFICATION SCREEN */
void vn_notif(char *title, char *text, char frame_vertical, char frame_horizontal,
              VN_UI_TEXT vnt_frame, VN_UI_TEXT vnt_title, VN_UI_TEXT vnt_text, VN_UI_WIDGET vnw) {
  vn_bg(' ', vnt_text, vnw);
  vn_frame(frame_vertical, frame_horizontal, vnt_frame, vnw);

  vn_gotoxy(vnw.abs_pos[0] + vnw.width / 2 - (int)strlen(title) / 2,
            vnw.abs_pos[1] + 1); /* TITLE POSITION */
  vn_printf(title, vnt_title.color_fg, vnt_title.color_bg, vnt_title.text_style);

  VN_UI_WIDGET vnw_changed = vnw;
  vnw_changed.abs_pos[0] += 2;
  vnw_changed.abs_pos[1] += 2;
  vnw_changed.width = vnw.width - 3;
  vnw_changed.height = vnw.height - 3;
  vn_label(text, vnt_text, vnw_changed); /* TEXT */
}

/* -------------------------------- LIST ----------------------------------- */

static int utf8_prefix(const char *s, int cols) {
  int i = 0;
  while (s[i] && cols > 0) {
    i++;
    while ((s[i] & 0xC0) == 0x80)
      i++;

    cols--;
  }

  return i;
}

static void print_fit(char *s, int max_cols, VN_UI_TEXT attr) {
  if (max_cols <= 0)
    return;

  if (s[utf8_prefix(s, max_cols)] == '\0') {
    vn_print(s, attr);
    return;
  }

  char buf[1024];
  int dots = max_cols < 3 ? max_cols : 3;
  int n = (int)utf8_prefix(s, max_cols - dots);

  snprintf(buf, sizeof(buf), "%.*s%.*s", n, s, dots, "...");

  vn_print(buf, attr);
}

/* DRAW LIST */
void vn_list_draw(VN_UI_LIST *l) {
  if (!l) {
    fprintf(stderr, "vn_list_draw: Invalid list!\n");
    return;
  }

  VN_UI_WIDGET content = vn_widget_begin(&l->base); /* resolve + bg + frame */

  int rows = content.height;
  int cols = content.width;
  if (rows <= 0 || cols <= 0 || !l->items)
    return;

  if (l->show_help && l->help_msg) {
    vn_gotoxy(content.abs_pos[0], content.abs_pos[1] + content.height - 1);
    print_fit((char *)l->help_msg, cols, l->base.default_attr);
  }

  // Scroll
  if (l->current_item < l->offset)
    l->offset = l->current_item;
  if (l->current_item >= l->offset + rows)
    l->offset = l->current_item - rows + 1;

  l->offset = MAX(0, MIN(l->offset, l->len - rows));

  for (int row = 0; row < rows && l->offset + row < l->len; row++) {
    int i = l->offset + row;
    bool current = i == l->current_item;
    bool selected = l->allow_multiple_selection && l->selected_items && l->selected_items[i];

    VN_UI_TEXT attr = current ? l->current_text_attr : l->base.default_attr;
    if (selected)
      attr = l->selected_text_attr;
    if (current)
      snprintf(attr.text_style, sizeof(attr.text_style), "%s" vn_text_inverse,
               l->current_text_attr.text_style);

    char buf[1024];
    snprintf(buf, sizeof(buf), "%d. %s", i + 1, l->items[i].data);
    vn_gotoxy(content.abs_pos[0], content.abs_pos[1] + row);
    print_fit(buf, cols, attr);
  }

  // `^` `v` symbols on frame
  if (l->base.has_frame && cols >= 2) {
    int x = l->base.abs_pos[0] + l->base.width - 2;
    if (l->offset > 0) {
      vn_gotoxy(x, l->base.abs_pos[1]);
      vn_print("^", l->base.frame.attr);
    }

    if (l->offset + rows < l->len) {
      vn_gotoxy(x, l->base.abs_pos[1] + l->base.height - 1);
      vn_print("v", l->base.frame.attr);
    }
  }
}

#endif /* VN_UI_IMPLEMENTATION */
