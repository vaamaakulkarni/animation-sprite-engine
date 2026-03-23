#include "animate.h"

#include <stdlib.h>

/* ── internal structs ──────────────────────────────────────────────────── */

struct sprite {
    size_t   width;
    size_t   height;
    color_t *pixels;
    size_t   ref_count;
};

struct sprite_placement {
    struct sprite          *sprite;
    struct canvas          *canvas;
    struct sprite_placement *next;
    struct sprite_placement *prev;
    ssize_t x;
    ssize_t y;
    ssize_t vx;
    ssize_t vy;
    ssize_t ax;
    ssize_t ay;
};

struct canvas {
    size_t   width;
    size_t   height;
    color_t  background_color;
    struct sprite_placement *head;   /* bottom layer */
    struct sprite_placement *tail;   /* top layer    */
};

/* ── bitmap file headers ───────────────────────────────────────────────── */

struct bitmap_header {
    uint8_t  magic[2];
    uint32_t size_bytes;
    uint16_t reserved[2];
    uint32_t pixel_offset;
} __attribute__((packed));

struct bitmapv5_header {
    uint32_t bV5Size;
    uint32_t bV5Width;
    uint32_t bV5Height;
    uint16_t bV5Planes;
    uint16_t bV5BitCount;
    uint32_t bV5Compression;
    uint32_t bV5SizeImage;
    uint32_t bV5XPelsPerMeter;
    uint32_t bV5YPelsPerMeter;
    uint32_t bV5ClrUsed;
    uint32_t bV5ClrImportant;
    uint32_t bV5RedMask;
    uint32_t bV5GreenMask;
    uint32_t bV5BlueMask;
    uint32_t bV5AlphaMask;
    uint32_t bV5CSType;
    uint8_t  bV5Endpoints[36];
    uint32_t bV5GammaRed;
    uint32_t bV5GammaGreen;
    uint32_t bV5GammaBlue;
    uint32_t bV5Intent;
    uint32_t bV5ProfileData;
    uint32_t bV5ProfileSize;
    uint32_t bV5Reserved;
};

/* ═══════════════════════════════════════════════════════════════════════════
 * Canvas
 * ═════════════════════════════════════════════════════════════════════════*/

struct canvas *animate_create_canvas(size_t height, size_t width,
                                     color_t background_color) {
    struct canvas *c = malloc(sizeof(struct canvas));
    if (c == NULL) {
        return NULL;
    }
    c->width            = width;
    c->height           = height;
    c->background_color = background_color;
    c->head             = NULL;
    c->tail             = NULL;
    return c;
}

void animate_destroy_canvas(struct canvas *canvas) {
    if (canvas == NULL) {
        return;
    }
    /* destroy every placement (does NOT free sprites per spec) */
    struct sprite_placement *curr = canvas->head;
    while (curr != NULL) {
        struct sprite_placement *next = curr->next;
        /* decrement ref count without freeing the sprite */
        curr->sprite->ref_count--;
        free(curr);
        curr = next;
    }
    free(canvas);
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Sprite creation
 * ═════════════════════════════════════════════════════════════════════════*/

struct sprite *animate_create_sprite(const char *file) {
    FILE *fp = fopen(file, "rb");
    if (fp == NULL) {
        return NULL;
    }

    struct bitmap_header   bh;
    struct bitmapv5_header b5;

    if (fread(&bh, sizeof(bh), 1, fp) != 1 ||
        fread(&b5, sizeof(b5), 1, fp) != 1) {
        fclose(fp);
        return NULL;
    }

    struct sprite *s = malloc(sizeof(struct sprite));
    if (s == NULL) {
        fclose(fp);
        return NULL;
    }

    s->width     = b5.bV5Width;
    s->height    = b5.bV5Height;
    s->ref_count = 0;
    s->pixels    = malloc(s->width * s->height * sizeof(color_t));
    if (s->pixels == NULL) {
        free(s);
        fclose(fp);
        return NULL;
    }

    /* BMP rows are stored bottom-to-top; read into a temp buffer then flip */
    color_t *tmp = malloc(s->width * s->height * sizeof(color_t));
    if (tmp == NULL) {
        free(s->pixels);
        free(s);
        fclose(fp);
        return NULL;
    }

    fseek(fp, (long)bh.pixel_offset, SEEK_SET);
    fread(tmp, sizeof(color_t), s->width * s->height, fp);
    fclose(fp);

    /* reverse row order: row 0 in our buffer = last row in file */
    for (size_t row = 0; row < s->height; row++) {
        size_t src_row = s->height - 1 - row;
        for (size_t col = 0; col < s->width; col++) {
            s->pixels[row * s->width + col] = tmp[src_row * s->width + col];
        }
    }
    free(tmp);
    return s;
}

struct sprite *animate_create_rectangle(size_t width, size_t height,
                                        color_t c, bool filled) {
    struct sprite *s = malloc(sizeof(struct sprite));
    if (s == NULL) {
        return NULL;
    }
    s->width     = width;
    s->height    = height;
    s->ref_count = 0;
    s->pixels    = malloc(width * height * sizeof(color_t));
    if (s->pixels == NULL) {
        free(s);
        return NULL;
    }

    for (size_t row = 0; row < height; row++) {
        for (size_t col = 0; col < width; col++) {
            size_t idx = row * width + col;
            if (filled) {
                s->pixels[idx] = c;
            } else {
                /* only paint the border */
                if (row == 0 || row == height - 1 ||
                    col == 0 || col == width  - 1) {
                    s->pixels[idx] = c;
                } else {
                    s->pixels[idx] = 0x00000000; /* transparent */
                }
            }
        }
    }
    return s;
}

struct sprite *animate_create_circle(size_t radius, color_t c, bool filled) {
    (void)filled; /* reserved for future use */

    size_t diameter = 2 * radius + 1;

    struct sprite *s = malloc(sizeof(struct sprite));
    if (s == NULL) {
        return NULL;
    }
    s->width     = diameter;
    s->height    = diameter;
    s->ref_count = 0;
    s->pixels    = malloc(diameter * diameter * sizeof(color_t));
    if (s->pixels == NULL) {
        free(s);
        return NULL;
    }

    for (size_t row = 0; row < diameter; row++) {
        for (size_t col = 0; col < diameter; col++) {
            int x = (int)col - (int)radius;
            int y = (int)row - (int)radius;
            size_t idx = row * diameter + col;
            if (x * x + y * y <= (int)(radius * radius)) {
                s->pixels[idx] = c;
            } else {
                s->pixels[idx] = 0x00000000;
            }
        }
    }
    return s;
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Sprite destruction
 * ═════════════════════════════════════════════════════════════════════════*/

bool animate_destroy_sprite(struct sprite *sprite) {
    if (sprite == NULL) {
        return false;
    }
    /* still referenced by at least one placement */
    if (sprite->ref_count > 0) {
        return false;
    }
    free(sprite->pixels);
    free(sprite);
    return true;
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Placement – O(1) insert at tail (top layer)
 * ═════════════════════════════════════════════════════════════════════════*/

struct sprite_placement *animate_place_sprite(struct canvas *canvas,
                                              struct sprite *sprite,
                                              ssize_t x, ssize_t y) {
    if (canvas == NULL || sprite == NULL) {
        return NULL;
    }
    struct sprite_placement *p = malloc(sizeof(struct sprite_placement));
    if (p == NULL) {
        return NULL;
    }

    p->canvas = canvas;
    p->sprite = sprite;
    p->x  = x;  p->y  = y;
    p->vx = 0;  p->vy = 0;
    p->ax = 0;  p->ay = 0;
    p->next = NULL;
    p->prev = canvas->tail;

    sprite->ref_count++;

    if (canvas->head == NULL) {
        canvas->head = p;
        canvas->tail = p;
    } else {
        canvas->tail->next = p;
        canvas->tail       = p;
    }
    return p;
}

/* ── helper: unlink a placement from its canvas list (does NOT free) ───── */
static void unlink_placement(struct sprite_placement *p) {
    struct canvas *c = p->canvas;

    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        c->head = p->next;
    }

    if (p->next != NULL) {
        p->next->prev = p->prev;
    } else {
        c->tail = p->prev;
    }

    p->prev = NULL;
    p->next = NULL;
}

/* ── helper: insert p immediately after 'after' (NULL → insert at head) ── */
static void insert_after(struct canvas *c,
                         struct sprite_placement *after,
                         struct sprite_placement *p) {
    if (after == NULL) {
        /* insert at head */
        p->prev = NULL;
        p->next = c->head;
        if (c->head != NULL) {
            c->head->prev = p;
        } else {
            c->tail = p;
        }
        c->head = p;
    } else {
        p->prev       = after;
        p->next       = after->next;
        after->next   = p;
        if (p->next != NULL) {
            p->next->prev = p;
        } else {
            c->tail = p;
        }
    }
}

/* ── helper: insert p immediately before 'before' (NULL → insert at tail) */
static void insert_before(struct canvas *c,
                          struct sprite_placement *before,
                          struct sprite_placement *p) {
    if (before == NULL) {
        /* insert at tail */
        p->next = NULL;
        p->prev = c->tail;
        if (c->tail != NULL) {
            c->tail->next = p;
        } else {
            c->head = p;
        }
        c->tail = p;
    } else {
        p->next        = before;
        p->prev        = before->prev;
        before->prev   = p;
        if (p->prev != NULL) {
            p->prev->next = p;
        } else {
            c->head = p;
        }
    }
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Layer reordering – all O(1)
 * ═════════════════════════════════════════════════════════════════════════*/

/* Move one step toward the top (tail) */
void animate_placement_up(struct sprite_placement *p) {
    if (p == NULL || p->next == NULL) {
        return; /* already at top */
    }
    struct sprite_placement *swap = p->next;
    unlink_placement(p);
    insert_after(p->canvas, swap, p);
}

/* Move one step toward the bottom (head) */
void animate_placement_down(struct sprite_placement *p) {
    if (p == NULL || p->prev == NULL) {
        return; /* already at bottom */
    }
    struct sprite_placement *swap = p->prev;
    unlink_placement(p);
    insert_before(p->canvas, swap, p);
}

/* Move to top layer (tail) – O(1) */
void animate_placement_top(struct sprite_placement *p) {
    if (p == NULL || p->canvas->tail == p) {
        return;
    }
    unlink_placement(p);
    insert_before(p->canvas, NULL, p); /* NULL → insert at tail */
}

/* Move to bottom layer (head) – O(1) */
void animate_placement_bottom(struct sprite_placement *p) {
    if (p == NULL || p->canvas->head == p) {
        return;
    }
    unlink_placement(p);
    insert_after(p->canvas, NULL, p); /* NULL → insert at head */
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Placement destruction
 * ═════════════════════════════════════════════════════════════════════════*/

void animate_destroy_placement(struct sprite_placement *p) {
    if (p == NULL) {
        return;
    }
    unlink_placement(p);
    p->sprite->ref_count--;
    free(p);
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Animation parameters
 * ═════════════════════════════════════════════════════════════════════════*/

void animate_set_animation_params(struct sprite_placement *p,
                                  ssize_t vx, ssize_t vy,
                                  ssize_t ax, ssize_t ay) {
    if (p == NULL) {
        return;
    }
    p->vx = vx;
    p->vy = vy;
    p->ax = ax;
    p->ay = ay;
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Frame generation
 * ═════════════════════════════════════════════════════════════════════════*/

size_t animate_frame_size_bytes(struct canvas *canvas) {
    if (canvas == NULL) {
        return 0;
    }
    return canvas->width * canvas->height * sizeof(color_t);
}

void animate_generate_frame(struct canvas *canvas,
                            size_t frame, size_t frame_rate,
                            void *buf) {
    if (canvas == NULL || buf == NULL) {
        return;
    }

    color_t *pixels      = (color_t *)buf;
    size_t   total       = canvas->width * canvas->height;

    /* fill background – alpha always 0xFF in final frame */
    color_t bg = (canvas->background_color & 0x00FFFFFF) | 0xFF000000;
    for (size_t i = 0; i < total; i++) {
        pixels[i] = bg;
    }

    /* compute time for this frame */
    float t = (frame_rate > 0)
              ? (float)frame / (float)frame_rate
              : 0.0f;

    /* walk placement list from bottom (head) to top (tail) */
    struct sprite_placement *p = canvas->head;
    while (p != NULL) {
        /* physics: p = p0 + v*t + a*t^2/2  (integer arithmetic) */
        ssize_t draw_x = p->x + p->vx * (ssize_t)frame
                         + p->ax * (ssize_t)(frame * frame) / 2;
        ssize_t draw_y = p->y + p->vy * (ssize_t)frame
                         + p->ay * (ssize_t)(frame * frame) / 2;

        (void)t; /* used if animate_fn extension is ever added */

        /* blit sprite pixels */
        for (size_t row = 0; row < p->sprite->height; row++) {
            for (size_t col = 0; col < p->sprite->width; col++) {
                ssize_t cx = draw_x + (ssize_t)col;
                ssize_t cy = draw_y + (ssize_t)row;

                /* clip to canvas */
                if (cx < 0 || cy < 0 ||
                    (size_t)cx >= canvas->width ||
                    (size_t)cy >= canvas->height) {
                    continue;
                }

                color_t pixel = p->sprite->pixels[row * p->sprite->width + col];

                /* skip fully transparent pixels */
                if ((pixel & 0xFF000000) == 0) {
                    continue;
                }

                /* write to buffer with alpha forced to 0xFF */
                pixels[(size_t)cy * canvas->width + (size_t)cx] =
                    (pixel & 0x00FFFFFF) | 0xFF000000;
            }
        }
        p = p->next;
    }
}

/* ═══════════════════════════════════════════════════════════════════════════
 * Optional extension stub
 * ═════════════════════════════════════════════════════════════════════════*/

void animate_set_animation_funtion(struct sprite_placement *p,
                                   animate_fn fn, void *priv) {
    /* optional extension – not required for this release */
    (void)p;
    (void)fn;
    (void)priv;
}