// #include "animate.h"


// #include <stdio.h>
// #include <stdlib.h>


// struct sprite {
//    size_t width;
//    size_t height;
//    color_t *pixels;
//    size_t ref_count;
// };


// struct sprite_placement {
//    struct sprite *sprite;
//    struct canvas *canvas;
//    struct sprite_placement *next;
//    struct sprite_placement *prev;
//    ssize_t x;
//    ssize_t y;
//    ssize_t vx;
//    ssize_t vy;
//    ssize_t ax;
//    ssize_t ay;


// };


// struct canvas {
//    size_t width;
//    size_t height;
//    color_t background_color;


//    struct sprite_placement *head;
//    struct sprite_placement *tail;
// };




// /* This is the header structure that we can expect to find at position 0 in a bitmap file. */
// struct bitmap_header {
//    uint8_t  magic[2];          // Expect {'B', 'M'}
//    uint32_t size_bytes;        // Size of the file in bytes
//    uint16_t reserved[2];
//    uint32_t pixel_offset;      // Starting address of pixel data
// // Don't pad this struct for alignment
// } __attribute__((packed));


// /*
// * This header immediately follows bitmap_header in the file.
// * You may ignore all fields except bV5Width and bV5Height, unless you'd like to validate
// * the image format
// */
// struct bitmapv5_header {
//                               // Offset     Size Description
//    uint32_t bV5Size         ; // 0x00          4 Size of this header (124 bytes)
//    uint32_t bV5Width        ; // 0x04          4 Width of the bitmap in pixels
//    uint32_t bV5Height       ; // 0x08          4 Height of the bitmap in pixels
//    uint16_t bV5Planes       ; // 0x0C          2 Number of planes (must be 1)
//    uint16_t bV5BitCount     ; // 0x0E          2 Bits per pixel (e.g., 32)
//    uint32_t bV5Compression  ; // 0x10          4 BI_RGB (0), BI_BITFIELDS (3)
//    uint32_t bV5SizeImage    ; // 0x14          4 Size of image data (0 if uncompressed)
//    uint32_t bV5XPelsPerMeter; // 0x18          4 Horizontal pixels per meter
//    uint32_t bV5YPelsPerMeter; // 0x1C          4 Vertical pixels per meter
//    uint32_t bV5ClrUsed      ; // 0x20          4 Number of color indices used
//    uint32_t bV5ClrImportant ; // 0x24          4 Number of important colors
//    uint32_t bV5RedMask      ; // 0x28          4 Color mask for red component
//    uint32_t bV5GreenMask    ; // 0x2C          4 Color mask for green component
//    uint32_t bV5BlueMask     ; // 0x30          4 Color mask for blue component
//    uint32_t bV5AlphaMask    ; // 0x34          4 Color mask for alpha channel
//    uint32_t bV5CSType       ; // 0x38          4 Color space type (e.g., LCS_CALIBRATED_RGB)
//    uint8_t  bV5Endpoints[36]; // 0x3C-0x5B    36 CIE XYZ color space endpoints
//    uint32_t bV5GammaRed     ; // 0x5C          4 Gamma red component
//    uint32_t bV5GammaGreen   ; // 0x60          4 Gamma green component
//    uint32_t bV5GammaBlue    ; // 0x64          4 Gamma blue component
//    uint32_t bV5Intent       ; // 0x68          4 Rendering intent
//    uint32_t bV5ProfileData  ; // 0x6C          4 Offset to ICC profile data
//    uint32_t bV5ProfileSize  ; // 0x70          4 Size of embedded profile data
//    uint32_t bV5Reserved     ; // 0x74          4 Reserved (must be 0)
// };




// struct canvas* animate_create_canvas(size_t height, size_t width,
//                                     color_t background_color){
//    struct canvas* c = malloc(sizeof(struct canvas)); //
//    if (c == NULL){
//        return NULL;
//    }
//    c->width = width;
//    c->height = height;
//    c->background_color = background_color;


//    c->head = NULL;
//    c->tail = NULL;


//    return c;
// }
// // we store the sprites in an array, in our memory. But then on the canvas we are using
// //a doubly linked list for insertion and deletion.
// struct sprite* animate_create_sprite(const char* file) {
//    FILE *fp = fopen(file,"rb");
//    if (fp == NULL){
//        return NULL;;
//    }
//    struct bitmap_header header;
//    struct bitmapv5_header bh5; // contains information about how many pixels wide and pixel tall the image is
  
//    //to read the first label
//    fread(&header, sizeof(struct bitmap_header), 1, fp);
//    //read the second label
//    fread(&bh5, sizeof(struct bitmapv5_header), 1, fp);
//    // to find where the pixels begin
//    fseek(fp, header.pixel_offset, SEEK_SET);


//    // create the struct box by itself:
//    struct sprite *s = malloc(sizeof(struct sprite));
//    if (s==NULL){
//        fclose(fp);
//        return NULL;
//    }


//    // the dimensions extracted
//    s -> width = bh5.bV5Width;
//    s -> height = bh5.bV5Height;
//    s -> ref_count = 0;
//    s -> pixels = malloc((s-> width * s -> height*sizeof(color_t)));
//    if (s-> pixels == NULL){
//        free(s);
//        fclose(fp);
//        return NULL;
//        }
//        fseek(fp, header.pixel_offset, SEEK_SET);
//        // Read rows from the file and place them from bottom to top in your array
//        for (int i = (int)s->height - 1; i >= 0; i--) {
//         color_t* row_destination = &s->pixels[i * s->width];
//         fread(row_destination, sizeof(color_t), s->width, fp);
//        }
//     fclose(fp);
//     return s;


// }


// // So we know that the circle is filled only. we have to malloc size of shape structure, i.e circle.
// struct sprite* animate_create_circle(size_t radius, color_t c, bool filled) {


//    // have to define the dimesions, the total width and height based on the radius. where we store the circle sprite. So essentially need the diameter


//    size_t totalWidth = (2*radius) +1 ;
//    size_t totalHeight = (2*radius) +1;




//    // create struct sprite to store the circle.
//    struct sprite* circle = malloc(sizeof(struct sprite));
//    if (circle == NULL){
//        return NULL;
//    }
//    circle -> ref_count = 0; // ref_count
//    // initialise the width, height and colour.
//    circle -> width = totalWidth;
//    circle -> height = totalHeight ;
   
//    // we have to allocate memory for the pixels that will be filled in
//    circle -> pixels = malloc(totalWidth * totalHeight * sizeof(color_t));
//    if (circle -> pixels == NULL){
//        free (circle);
//        return NULL;
//    }
//    // now I have to color in each pixel using the formula given. first need to check if x is within the circle, then if y is in the circle
//    for (size_t col = 0; col < totalHeight ; col++){
//        for (size_t row = 0; row < totalWidth; row++){
//            int x = row - radius; // subtract from center point, how far are we from center, either left or right
//            int y = col - radius; // either top or bottom
//            if (x*x + y*y <= radius*radius){
//                // if true we shade that location in the color
//               int index = (col * circle -> width) + row;
//               circle -> pixels[index] = c;
//            }
//            else{
//                int index = (col * circle -> width) + row;
//                 circle -> pixels[index] = 0;
//            }
          
//        }
//    }
//    return circle;


// }
// struct sprite* animate_create_rectangle(size_t width, size_t height,
//                                        color_t c, bool filled){
//    // first need to calculate area and create a struct sprite to store the rectangle "sprite"
//    size_t area = width * height;
//    struct sprite* rectangle = malloc(sizeof(struct sprite));
//    if (rectangle == NULL){
//        return NULL;
//    }
  
//    // Allocate memory for the actual pixels
//    rectangle->pixels = malloc(area * sizeof(color_t));
//    if (rectangle->pixels == NULL) {
//        free(rectangle);
//        return NULL;
//    }

//    // for this struct space, we want to store this rectangle in it. first initialising all this specifics rectangle height, width, color, if filled and area.
//    rectangle->width = width;
//    rectangle->height = height;
//    rectangle->ref_count = 0;

//    // have to paint the edges (or fill everything if filled == true)
//    for(size_t i = 0; i < height; i++){
//        for(size_t j = 0; j < width; j++){
//            size_t index = (i * width) + j;

//            if(filled == true){
//                rectangle->pixels[index] = c;
//            }
//            else{
//                if(i == 0 || j == 0 || i == height - 1 || j == width - 1){
//                    rectangle->pixels[index] = c;
//                }
//                else{
//                    rectangle->pixels[index] = 0;
//                }
//            }
//        }
//    }
//    return rectangle;
// }

// bool animate_destroy_sprite(struct sprite* sprite) {
//     if (sprite == NULL) return 1;
//     if (sprite->ref_count > 0) return 1;  // Still in use by placements
//     free(sprite->pixels);
//     free(sprite);
//     return 0;
// }






// //This is where we are placing a sprite on a canvas. When we call this, return pointer, where we move
// //that specific pointer so its O(1)
// struct sprite_placement* animate_place_sprite(struct canvas* canvas,
//                                              struct sprite* sprite,
//                                              ssize_t x, ssize_t y) {
//    // reserve new memory for the new struct sprite_placement
//    struct sprite_placement* p = malloc(sizeof(struct sprite_placement));
//    if(p == NULL){
//        return NULL;
//    }
//    p->canvas = canvas;// initialise the canvas variable
//    p->sprite = sprite; // initialise the sprite variable
//    p-> x = x;
//    p -> y = y;


//    sprite -> ref_count ++; // to keep track of how many instances of that sprite we have, cannot delete
//    // for velocity and acceleration we set to 0, so garbage data is not place in that memory.

//    p->vx = 0;
//    p-> vy = 0;
//    p-> ax = 0;
//    p-> ay=0;


//    // to store on top layer of canvas. We are simply creating the existance of that sprite onto the frame.


//    p-> next = NULL; // tail
//    p-> prev = canvas -> tail;// why do we have this?


//    if(canvas-> head == NULL){ // if canvas -> head is null, that mean no head exists, such that no tail exists either. p becomes head and tail
//    canvas->head = p;
//    canvas-> tail = p; 
//    }
//    else{
//     p->prev = canvas->tail;
//     canvas->tail->next = p;
//     canvas -> tail = p;
//    }


//    return p;


// }
// void animate_placement_up(struct sprite_placement* sprite_placement){
//    // if we are raising the sprite one level towards the top layer, we know that the head is at the bottom and the tail is at the top.
//    //this means we are moving the sprite towards the tail.
//    // in sprite placement, have x and y coordinates. and also have location in memory. we are swapping the sprite.


//    // if v is NULL so the sprite doesn't exist or if the sprite is already the tail. cannot move "up"
//    if (sprite_placement == NULL || sprite_placement->next == NULL) {
//        return;
//    }


//    struct sprite_placement* v = sprite_placement;
//    struct sprite_placement* before_v = v->prev;
//    struct sprite_placement* n = v->next; // v's next
//    struct sprite_placement* n_next = n->next;


//    // first case: check if before_v exists
//    if (before_v != NULL){
//        before_v->next = n;
//    }
//    else {
//        // v was head, now n becomes new head
//        v->canvas->head = n;
//    }


//    // check if after_n exists or was n the tail, such that v becomes the new tail
//    if (n_next == NULL){
//        v->canvas->tail = v;
//    }
//    v->next = n_next;


//    n->prev = before_v;
//    n->next = v;
//    v->prev = n;


//    if (n_next != NULL) {
//        n_next->prev = v;
//    }
// }
// void animate_placement_down(struct sprite_placement* sprite_placement){
//    if (sprite_placement == NULL || sprite_placement -> prev == NULL){
//        return;
//    }
//    struct sprite_placement* d = sprite_placement;
//    struct sprite_placement* before_d = d-> prev;
//    // node before before_d
//    struct sprite_placement* a = before_d -> prev;
//    // node after d
//    struct sprite_placement * c = d->next;


//    // checks if before_d exists, if not that means d is already head, else d becomes new head
//    if(before_d != NULL){
//        before_d -> next = d;
//    }
//    else{
//        // dont know why are we doing this
//        before_d -> canvas -> tail = d;
//    }
//    if(a != NULL){
//        a -> next = d ;
//    }
//    else{
//        d -> canvas -> head = d;
//    }




//    if(c != NULL){
//        c -> prev= before_d;
//    }
//    else{
//        d -> canvas -> tail = before_d;
//    }
//    d -> prev = a;
//    d-> next = before_d;
//    before_d -> next = c;
  
// }


// void animate_placement_top(struct sprite_placement* sprite_placement){
//    // this deals if if we are moving a position in memory that doesn't contain anything or that the tail is empty, such that the sprite is already the tail
//    if (sprite_placement == NULL || sprite_placement -> next == NULL || sprite_placement -> canvas == NULL){
//        return; // void
//    }
//    // initalise the variables
//    struct sprite_placement * toMove = sprite_placement;
//    // q's previous node
//    struct sprite_placement* beforeNode = toMove-> prev;
//    //q's next node
//    struct sprite_placement * afterNode = toMove-> next;
//    // tail node
//    struct sprite_placement* oldTail = toMove -> canvas -> tail;


//    // we check if beforeNode is null or not, if not we know the node toMove is somewhere in the middle
//    if(beforeNode != NULL){
//        beforeNode -> next = afterNode;
//        afterNode -> prev= beforeNode;
//    }
//    else{
//        // otherwise toMove is the head
//        toMove -> canvas -> head = afterNode;
//        if (afterNode != NULL){
//            afterNode -> prev = NULL; // it is the head
//        }
//    }
//    // to reduce the same code being showed twice, put it outside the loop.
//     oldTail -> next = toMove;
//     toMove -> prev = oldTail;
//     toMove -> next = NULL;
//     toMove-> canvas -> tail = toMove;




// }
// void animate_placement_bottom(struct sprite_placement* sprite_placement){
//    if(sprite_placement == NULL || sprite_placement -> prev == NULL || sprite_placement -> canvas == NULL){
//        return; //void;
//    }
//    // initalise the variables
//    struct sprite_placement* toMove = sprite_placement;
//    struct sprite_placement* before_Node = toMove -> prev;
//    struct sprite_placement* after_Node = toMove -> next;
//    struct sprite_placement* oldHead = toMove -> canvas -> head;


//    // check if after_node is null or not, if it is means that toMove is the tail


//    if(after_Node != NULL){
//        after_Node -> prev = before_Node;
//        before_Node -> next = after_Node;
//    }
//    else{
//        // means it was the tail such that after_Node == NULL
//        if(before_Node != NULL){
//            before_Node -> next = NULL;
//        }
//        // no changes to the prev of before_node.
//        toMove -> canvas -> tail = before_Node;
//    }
//    // the changes we make to toMove node;
//    toMove -> prev = NULL;
//    toMove -> next = oldHead;
//    toMove -> canvas -> head = toMove;


// }
// void animate_destroy_placement(struct sprite_placement* sprite_placement) {
//     if (sprite_placement == NULL) {
//         return;
//     }

//     struct sprite_placement* node_d = sprite_placement;
//     struct canvas* canvas = node_d->canvas;

//     // 1. DISCONNECT FROM LINKED LIST FIRST
//     // We do this before touching the sprite or freeing memory
//     if (canvas != NULL) {
//         struct sprite_placement* before_d = node_d->prev;
//         struct sprite_placement* after_d = node_d->next;

//         if (canvas->head == node_d && canvas->tail == node_d) {
//             canvas->head = NULL;
//             canvas->tail = NULL;
//         } else if (canvas->head == node_d) {
//             canvas->head = after_d;
//             if (after_d) after_d->prev = NULL;
//         } else if (canvas->tail == node_d) {
//             canvas->tail = before_d;
//             if (before_d) before_d->next = NULL;
//         } else {
//             if (before_d) before_d->next = after_d;
//             if (after_d) after_d->prev = before_d;
//         }
//     }

//     // 2. HANDLE THE SPRITE DECREMENT
//     struct sprite* s = node_d->sprite;
//     if (s != NULL) {
//         node_d->sprite -> ref_count--;
//     }

//     // 4. FINALLY FREE THE PLACEMENT
//     free(node_d);
// }



// void animate_set_animation_params(struct sprite_placement* sprite_placement,
//                                  ssize_t vx, ssize_t vy,
//                                  ssize_t ax, ssize_t ay){
//    if (sprite_placement == NULL){
//        return;
//    }
//    sprite_placement -> vx = vx;
//    sprite_placement -> vy = vy;
//    sprite_placement -> ax = ax;
//    sprite_placement -> ay = ay;
// }


// void animate_destroy_canvas(struct canvas* canvas){
//    if (canvas == NULL){
//        return;
//    }
  
//    struct sprite_placement* curr = canvas-> head;
//    while (curr!= NULL){
//        // to save the next actor before we delete the current one
//        struct sprite_placement* next_actor = curr-> next;
//        animate_destroy_placement(curr);
//        curr = next_actor;
//    }
//    free(canvas);
// }


// size_t animate_frame_size_bytes(struct canvas* canvas){
//    if (canvas == NULL){
//        return 0;
//    }
//    size_t bbp = sizeof(color_t);


//    return (canvas -> width) * (canvas ->height) *bbp;


// }

// void animate_generate_frame(const struct canvas* canvas, size_t frame,
//                             size_t frame_rate, void* buf) {
//     if (canvas == NULL || buf == NULL) {
//         return;
//     }

//     color_t* frame_pixels = (color_t*)buf;
    
//     // 1. Fill the entire buffer with the background color
//     // Ensure alpha is 0xFF as per spec
//     color_t bg_color = canvas->background_color | 0xFF000000;
//     for (size_t i = 0; i < canvas->width * canvas->height; i++) {
//         frame_pixels[i] = bg_color;
//     }

//     // Calculate time t for the current frame
//     double t = (double)frame / (double)frame_rate;

//     // 2. Iterate through the placements from head to tail (back to front)
//     struct sprite_placement* curr = canvas->head;
//     while (curr != NULL) {
//         struct sprite* s = curr->sprite;
//         if (s == NULL || s->pixels == NULL) {
//             curr = curr->next;
//             continue;
//         }

//         // 3. Calculate position for THIS frame using the spec formula:
//         // p = p0 + vt + (at^2)/2
//         ssize_t draw_x = curr->x + (ssize_t)(curr->vx * t) + (ssize_t)(0.5 * curr->ax * t * t);
//         ssize_t draw_y = curr->y + (ssize_t)(curr->vy * t) + (ssize_t)(0.5 * curr->ay * t * t);

//         // 4. Render the sprite pixels onto the frame
//         for (size_t ly = 0; ly < s->height; ly++) {
//             for (size_t lx = 0; lx < s->width; lx++) {
//                 // Calculate global canvas coordinates
//                 ssize_t gx = draw_x + (ssize_t)lx;
//                 ssize_t gy = draw_y + (ssize_t)ly;

//                 // BOUNDARY CHECK: Crucial to prevent Return Code 1 (Segfault)
//                 if (gx >= 0 && gx < (ssize_t)canvas->width &&
//                     gy >= 0 && gy < (ssize_t)canvas->height) {
                    
//                     color_t pixel = s->pixels[ly * s->width + lx];
                    
//                     // SPEC: Only draw if alpha is non-zero
//                     if ((pixel >> 24) != 0) {
//                         size_t canvas_idx = (size_t)gy * canvas->width + (size_t)gx;
//                         // SPEC: Set final alpha to 0xFF
//                         frame_pixels[canvas_idx] = pixel | 0xFF000000;
//                     }
//                 }
//             }
//         }
//         curr = curr->next;
//     }
// }




// // Optional extension
// void animate_set_animation_function(struct sprite_placement* sprite_placement,
//                                    animate_fn, void* priv) {
                                    
// }
#include "animate.h"

#include <stdio.h>
#include <stdlib.h>

// sprite struct stores the pixel data for a graphical object.
// sprite data is stored only once in memory regardless of how many times it is placed,
// which is why we use ref_count to track usage before freeing.
struct sprite {
   size_t width;
   size_t height;
   color_t *pixels;
   size_t ref_count; // tracks how many placements are using this sprite, cannot delete until 0
};

// sprite_placement represents one instance of a sprite placed onto a canvas.
// we store placements in a doubly linked list on the canvas for O(1) layer operations.
// head = bottom layer, tail = top layer.
struct sprite_placement {
   struct sprite *sprite;
   struct canvas *canvas;
   struct sprite_placement *next;
   struct sprite_placement *prev;
   ssize_t x;  // initial x position of the top-left pixel of the sprite on the canvas
   ssize_t y;  // initial y position of the top-left pixel of the sprite on the canvas
   ssize_t vx; // initial velocity in the x direction
   ssize_t vy; // initial velocity in the y direction
   ssize_t ax; // acceleration in the x direction
   ssize_t ay; // acceleration in the y direction
};

// canvas holds the drawing area and a doubly linked list of sprite placements ordered back to front
struct canvas {
   size_t width;
   size_t height;
   color_t background_color;

   struct sprite_placement *head; // bottom-most layer
   struct sprite_placement *tail; // top-most layer
};


/* This is the header structure that we can expect to find at position 0 in a bitmap file. */
struct bitmap_header {
   uint8_t  magic[2];          // Expect {'B', 'M'}
   uint32_t size_bytes;        // Size of the file in bytes
   uint16_t reserved[2];
   uint32_t pixel_offset;      // Starting address of pixel data
// Don't pad this struct for alignment
} __attribute__((packed));

/*
* This header immediately follows bitmap_header in the file.
* You may ignore all fields except bV5Width and bV5Height, unless you'd like to validate
* the image format
*/
struct bitmapv5_header {
                              // Offset     Size Description
   uint32_t bV5Size         ; // 0x00          4 Size of this header (124 bytes)
   uint32_t bV5Width        ; // 0x04          4 Width of the bitmap in pixels
   uint32_t bV5Height       ; // 0x08          4 Height of the bitmap in pixels
   uint16_t bV5Planes       ; // 0x0C          2 Number of planes (must be 1)
   uint16_t bV5BitCount     ; // 0x0E          2 Bits per pixel (e.g., 32)
   uint32_t bV5Compression  ; // 0x10          4 BI_RGB (0), BI_BITFIELDS (3)
   uint32_t bV5SizeImage    ; // 0x14          4 Size of image data (0 if uncompressed)
   uint32_t bV5XPelsPerMeter; // 0x18          4 Horizontal pixels per meter
   uint32_t bV5YPelsPerMeter; // 0x1C          4 Vertical pixels per meter
   uint32_t bV5ClrUsed      ; // 0x20          4 Number of color indices used
   uint32_t bV5ClrImportant ; // 0x24          4 Number of important colors
   uint32_t bV5RedMask      ; // 0x28          4 Color mask for red component
   uint32_t bV5GreenMask    ; // 0x2C          4 Color mask for green component
   uint32_t bV5BlueMask     ; // 0x30          4 Color mask for blue component
   uint32_t bV5AlphaMask    ; // 0x34          4 Color mask for alpha channel
   uint32_t bV5CSType       ; // 0x38          4 Color space type (e.g., LCS_CALIBRATED_RGB)
   uint8_t  bV5Endpoints[36]; // 0x3C-0x5B    36 CIE XYZ color space endpoints
   uint32_t bV5GammaRed     ; // 0x5C          4 Gamma red component
   uint32_t bV5GammaGreen   ; // 0x60          4 Gamma green component
   uint32_t bV5GammaBlue    ; // 0x64          4 Gamma blue component
   uint32_t bV5Intent       ; // 0x68          4 Rendering intent
   uint32_t bV5ProfileData  ; // 0x6C          4 Offset to ICC profile data
   uint32_t bV5ProfileSize  ; // 0x70          4 Size of embedded profile data
   uint32_t bV5Reserved     ; // 0x74          4 Reserved (must be 0)
};


struct canvas* animate_create_canvas(size_t height, size_t width,
                                    color_t background_color){
   struct canvas* c = malloc(sizeof(struct canvas)); //
   if (c == NULL){
       return NULL;
   }
   c->width = width;
   c->height = height;
   c->background_color = background_color;

   // no placements yet so list starts empty
   c->head = NULL;
   c->tail = NULL;

   return c;
}

// we store the sprites in an array, in our memory. But then on the canvas we are using
// a doubly linked list for insertion and deletion.
// NOTE: BMP rows are stored bottom-to-top, so we reverse row order on load
// so that index 0 in our pixel array corresponds to the top of the image.
struct sprite* animate_create_sprite(const char* file) {
   FILE *fp = fopen(file,"rb");
   if (fp == NULL){
       return NULL;;
   }
   struct bitmap_header header;
   struct bitmapv5_header bh5; // contains information about how many pixels wide and pixel tall the image is
  
   //to read the first label
   fread(&header, sizeof(struct bitmap_header), 1, fp);
   //read the second label
   fread(&bh5, sizeof(struct bitmapv5_header), 1, fp);

   // create the struct box by itself:
   struct sprite *s = malloc(sizeof(struct sprite));
   if (s==NULL){
       fclose(fp);
       return NULL;
   }

   // the dimensions extracted
   s -> width = bh5.bV5Width;
   s -> height = bh5.bV5Height;
   s -> ref_count = 0; // no placements reference this sprite yet
   s -> pixels = malloc(s->width * s->height * sizeof(color_t));
   if (s-> pixels == NULL){
       free(s);
       fclose(fp);
       return NULL;
   }

   // seek to pixel data only once, after both mallocs have succeeded
   fseek(fp, header.pixel_offset, SEEK_SET);
   // Read rows from the file and place them from bottom to top in your array
   // BMP stores rows bottom-to-top so we load the last row first so index 0 = top row visually
   for (int i = (int)s->height - 1; i >= 0; i--) {
       color_t* row_destination = &s->pixels[i * s->width];
       fread(row_destination, sizeof(color_t), s->width, fp);
   }
   fclose(fp);
   return s;
}

// So we know that the circle is filled only. we have to malloc size of shape structure, i.e circle.
// the 'filled' parameter is reserved for future use, only filled circles are currently supported.
struct sprite* animate_create_circle(size_t radius, color_t c, bool filled) {

   // have to define the dimesions, the total width and height based on the radius. where we store the circle sprite. So essentially need the diameter
   size_t totalWidth = (2*radius) +1 ;
   size_t totalHeight = (2*radius) +1;

   // create struct sprite to store the circle.
   struct sprite* circle = malloc(sizeof(struct sprite));
   if (circle == NULL){
       return NULL;
   }
   circle -> ref_count = 0; // ref_count
   // initialise the width, height and colour.
   circle -> width = totalWidth;
   circle -> height = totalHeight ;
   
   // we have to allocate memory for the pixels that will be filled in
   circle -> pixels = malloc(totalWidth * totalHeight * sizeof(color_t));
   if (circle -> pixels == NULL){
       free (circle);
       return NULL;
   }
   // now I have to color in each pixel using the formula given. first need to check if x is within the circle, then if y is in the circle
   for (size_t col = 0; col < totalHeight ; col++){
       for (size_t row = 0; row < totalWidth; row++){
           int x = row - radius; // subtract from center point, how far are we from center, either left or right
           int y = col - radius; // either top or bottom
           if (x*x + y*y <= (int)(radius*radius)){
               // if true we shade that location in the color
              int index = (col * circle -> width) + row;
              circle -> pixels[index] = c;
           }
           else{
               // outside the circle boundary so set to 0 (alpha=0 = transparent, skipped during frame compositing)
               int index = (col * circle -> width) + row;
                circle -> pixels[index] = 0;
           }
          
       }
   }
   return circle;
}

struct sprite* animate_create_rectangle(size_t width, size_t height,
                                       color_t c, bool filled){
   // first need to calculate area and create a struct sprite to store the rectangle "sprite"
   size_t area = width * height;
   struct sprite* rectangle = malloc(sizeof(struct sprite));
   if (rectangle == NULL){
       return NULL;
   }
  
   // Allocate memory for the actual pixels
   rectangle->pixels = malloc(area * sizeof(color_t));
   if (rectangle->pixels == NULL) {
       free(rectangle);
       return NULL;
   }

   // for this struct space, we want to store this rectangle in it. first initialising all this specifics rectangle height, width, color, if filled and area.
   rectangle->width = width;
   rectangle->height = height;
   rectangle->ref_count = 0;

   // have to paint the edges (or fill everything if filled == true)
   // interior pixels that are not painted are set to 0 (alpha=0 = transparent) so they don't overwrite the background
   for(size_t i = 0; i < height; i++){
       for(size_t j = 0; j < width; j++){
           size_t index = (i * width) + j;

           if(filled == true){
               rectangle->pixels[index] = c;
           }
           else{
               // border pixel: on any of the four edges
               if(i == 0 || j == 0 || i == height - 1 || j == width - 1){
                   rectangle->pixels[index] = c;
               }
               else{
                   // interior pixel is transparent so it won't overwrite the background during compositing
                   rectangle->pixels[index] = 0;
               }
           }
       }
   }
   return rectangle;
}

// returns 0 on success, 1 if the sprite is still in use by placements or is NULL
bool animate_destroy_sprite(struct sprite* sprite) {
    if (sprite == NULL) return 1;
    if (sprite->ref_count > 0) return 1;  // Still in use by placements
    free(sprite->pixels);
    free(sprite);
    return 0;
}


//This is where we are placing a sprite on a canvas. When we call this, return pointer, where we move
//that specific pointer so its O(1)
// we increment ref_count so the sprite cannot be freed while this placement still exists
struct sprite_placement* animate_place_sprite(struct canvas* canvas,
                                             struct sprite* sprite,
                                             ssize_t x, ssize_t y) {
   // reserve new memory for the new struct sprite_placement
   struct sprite_placement* p = malloc(sizeof(struct sprite_placement));
   if(p == NULL){
       return NULL;
   }
   p->canvas = canvas;// initialise the canvas variable
   p->sprite = sprite; // initialise the sprite variable
   p-> x = x;
   p -> y = y;

   sprite -> ref_count ++; // to keep track of how many instances of that sprite we have, cannot delete
   // for velocity and acceleration we set to 0, so garbage data is not place in that memory.

   p->vx = 0;
   p-> vy = 0;
   p-> ax = 0;
   p-> ay=0;

   // to store on top layer of canvas. We are simply creating the existance of that sprite onto the frame.
   // append to the tail of the list (top layer) -- O(1) via tail pointer
   p-> next = NULL; // tail
   p-> prev = canvas -> tail;// why do we have this?

   if(canvas-> head == NULL){ // if canvas -> head is null, that mean no head exists, such that no tail exists either. p becomes head and tail
   canvas->head = p;
   canvas-> tail = p; 
   }
   else{
    // link the old tail forward to the new node, then update tail
    p->prev = canvas->tail;
    canvas->tail->next = p;
    canvas -> tail = p;
   }

   return p;
}

void animate_placement_up(struct sprite_placement* sprite_placement){
   // if we are raising the sprite one level towards the top layer, we know that the head is at the bottom and the tail is at the top.
   //this means we are moving the sprite towards the tail.
   // in sprite placement, have x and y coordinates. and also have location in memory. we are swapping the sprite.

   // if v is NULL so the sprite doesn't exist or if the sprite is already the tail. cannot move "up"
   if (sprite_placement == NULL || sprite_placement->next == NULL) {
       return;
   }

   struct sprite_placement* v = sprite_placement;
   struct sprite_placement* before_v = v->prev;
   struct sprite_placement* n = v->next; // v's next
   struct sprite_placement* n_next = n->next;

   // first case: check if before_v exists
   if (before_v != NULL){
       before_v->next = n;
   }
   else {
       // v was head, now n becomes new head
       v->canvas->head = n;
   }

   // check if after_n exists or was n the tail, such that v becomes the new tail
   if (n_next == NULL){
       v->canvas->tail = v;
   }
   v->next = n_next;

   n->prev = before_v;
   n->next = v;
   v->prev = n;

   if (n_next != NULL) {
       n_next->prev = v;
   }
}

void animate_placement_down(struct sprite_placement* sprite_placement){
   if (sprite_placement == NULL || sprite_placement -> prev == NULL){
       return;
   }
   struct sprite_placement* d = sprite_placement;
   struct sprite_placement* before_d = d-> prev; // node currently below d
   // node before before_d
   struct sprite_placement* a = before_d -> prev;
   // node after d
   struct sprite_placement * c = d->next;

   // re-wire a (the node two steps below) to point forward to d
   // if a is NULL then before_d was the head, so d takes its place as the new head
   if(a != NULL){
       a -> next = d;
   }
   else{
       d -> canvas -> head = d;
   }

   // re-wire c (the node above d) to point back to before_d
   // if c is NULL then d was the tail, so before_d becomes the new tail
   if(c != NULL){
       c -> prev = before_d;
   }
   else{
       d -> canvas -> tail = before_d;
   }

   // perform the swap: d slides below before_d
   d -> prev = a;
   d -> next = before_d;
   before_d -> prev = d;
   before_d -> next = c;
}

void animate_placement_top(struct sprite_placement* sprite_placement){
   // this deals if if we are moving a position in memory that doesn't contain anything or that the tail is empty, such that the sprite is already the tail
   if (sprite_placement == NULL || sprite_placement -> next == NULL || sprite_placement -> canvas == NULL){
       return; // void
   }
   // initalise the variables
   struct sprite_placement * toMove = sprite_placement;
   // q's previous node
   struct sprite_placement* beforeNode = toMove-> prev;
   //q's next node
   struct sprite_placement * afterNode = toMove-> next;
   // tail node
   struct sprite_placement* oldTail = toMove -> canvas -> tail;

   // we check if beforeNode is null or not, if not we know the node toMove is somewhere in the middle
   if(beforeNode != NULL){
       beforeNode -> next = afterNode;
       afterNode -> prev= beforeNode;
   }
   else{
       // otherwise toMove is the head so afterNode becomes the new head
       toMove -> canvas -> head = afterNode;
       if (afterNode != NULL){
           afterNode -> prev = NULL; // it is the head
       }
   }
   // append toMove after the old tail, making it the new tail
   // to reduce the same code being showed twice, put it outside the loop.
    oldTail -> next = toMove;
    toMove -> prev = oldTail;
    toMove -> next = NULL;
    toMove-> canvas -> tail = toMove;
}

void animate_placement_bottom(struct sprite_placement* sprite_placement){
   if(sprite_placement == NULL || sprite_placement -> prev == NULL || sprite_placement -> canvas == NULL){
       return; //void;
   }
   // initalise the variables
   struct sprite_placement* toMove = sprite_placement;
   struct sprite_placement* before_Node = toMove -> prev;
   struct sprite_placement* after_Node = toMove -> next;
   struct sprite_placement* oldHead = toMove -> canvas -> head;

   // check if after_node is null or not, if it is means that toMove is the tail
   if(after_Node != NULL){
       // toMove was somewhere in the middle, bridge the gap
       after_Node -> prev = before_Node;
       before_Node -> next = after_Node;
   }
   else{
       // means it was the tail such that after_Node == NULL
       if(before_Node != NULL){
           before_Node -> next = NULL;
       }
       // no changes to the prev of before_node.
       toMove -> canvas -> tail = before_Node;
   }
   // prepend toMove before the old head, making it the new head
   toMove -> prev = NULL;
   toMove -> next = oldHead;
   toMove -> canvas -> head = toMove;
}

// removes the placement from the linked list, decrements the sprite ref_count,
// and frees the placement. does NOT free the sprite itself as it may still be used elsewhere.
void animate_destroy_placement(struct sprite_placement* sprite_placement) {
    if (sprite_placement == NULL) {
        return;
    }

    struct sprite_placement* node_d = sprite_placement;
    struct canvas* canvas = node_d->canvas;

    // 1. DISCONNECT FROM LINKED LIST FIRST
    // We do this before touching the sprite or freeing memory
    if (canvas != NULL) {
        struct sprite_placement* before_d = node_d->prev;
        struct sprite_placement* after_d = node_d->next;

        if (canvas->head == node_d && canvas->tail == node_d) {
            // only element in the list
            canvas->head = NULL;
            canvas->tail = NULL;
        } else if (canvas->head == node_d) {
            // removing the head, next node becomes the new head
            canvas->head = after_d;
            if (after_d) after_d->prev = NULL;
        } else if (canvas->tail == node_d) {
            // removing the tail, previous node becomes the new tail
            canvas->tail = before_d;
            if (before_d) before_d->next = NULL;
        } else {
            // removing a middle node, bridge the gap
            if (before_d) before_d->next = after_d;
            if (after_d) after_d->prev = before_d;
        }
    }

    // 2. HANDLE THE SPRITE DECREMENT
    // decrement ref_count now that this placement no longer uses the sprite
    struct sprite* s = node_d->sprite;
    if (s != NULL) {
        node_d->sprite -> ref_count--;
    }

    // 4. FINALLY FREE THE PLACEMENT
    free(node_d);
}


// position at time t is calculated as: p = p0 + vt + (at^2)/2
// where p0 is the initial position stored in the placement (x, y)
void animate_set_animation_params(struct sprite_placement* sprite_placement,
                                 ssize_t vx, ssize_t vy,
                                 ssize_t ax, ssize_t ay){
   if (sprite_placement == NULL){
       return;
   }
   sprite_placement -> vx = vx;
   sprite_placement -> vy = vy;
   sprite_placement -> ax = ax;
   sprite_placement -> ay = ay;
}

// frees all placements on the canvas then frees the canvas itself.
// sprites are NOT freed here, they must be destroyed separately by the caller.
void animate_destroy_canvas(struct canvas* canvas){
   if (canvas == NULL){
       return;
   }
  
   struct sprite_placement* curr = canvas-> head;
   while (curr!= NULL){
       // to save the next actor before we delete the current one
       struct sprite_placement* next_actor = curr-> next;
       animate_destroy_placement(curr);
       curr = next_actor;
   }
   free(canvas);
}

// the caller uses this to know how much memory to allocate before calling animate_generate_frame
size_t animate_frame_size_bytes(struct canvas* canvas){
   if (canvas == NULL){
       return 0;
   }
   size_t bbp = sizeof(color_t);

   return (canvas -> width) * (canvas ->height) *bbp;
}

// generates a single frame into the provided buffer.
// 1. fill the buffer with the background color (alpha forced to 0xFF as per spec)
// 2. calculate time t = frame / frame_rate for this frame number
// 3. iterate placements from head (bottom) to tail (top) so top-layer sprites overdraw lower ones
// 4. for each placement compute position using p = p0 + vt + (at^2)/2
// 5. for each sprite pixel, skip if alpha == 0 (transparent), otherwise write with alpha forced to 0xFF
void animate_generate_frame(const struct canvas* canvas, size_t frame,
                            size_t frame_rate, void* buf) {
    if (canvas == NULL || buf == NULL) {
        return;
    }

    color_t* frame_pixels = (color_t*)buf;
    
    // 1. Fill the entire buffer with the background color
    // Ensure alpha is 0xFF as per spec
    color_t bg_color = canvas->background_color | 0xFF000000;
    for (size_t i = 0; i < canvas->width * canvas->height; i++) {
        frame_pixels[i] = bg_color;
    }

    // Calculate time t for the current frame
    double t = (double)frame / (double)frame_rate;

    // 2. Iterate through the placements from head to tail (back to front)
    // head is bottom layer, tail is top layer, so later sprites overdraw earlier ones
    struct sprite_placement* curr = canvas->head;
    while (curr != NULL) {
        struct sprite* s = curr->sprite;
        if (s == NULL || s->pixels == NULL) {
            curr = curr->next;
            continue;
        }

        // 3. Calculate position for THIS frame using the spec formula:
        // p = p0 + vt + (at^2)/2
        ssize_t draw_x = curr->x + (ssize_t)(curr->vx * t) + (ssize_t)(0.5 * curr->ax * t * t);
        ssize_t draw_y = curr->y + (ssize_t)(curr->vy * t) + (ssize_t)(0.5 * curr->ay * t * t);

        // 4. Render the sprite pixels onto the frame
        for (size_t ly = 0; ly < s->height; ly++) {
            for (size_t lx = 0; lx < s->width; lx++) {
                // Calculate global canvas coordinates
                ssize_t gx = draw_x + (ssize_t)lx;
                ssize_t gy = draw_y + (ssize_t)ly;

                // BOUNDARY CHECK: Crucial to prevent Return Code 1 (Segfault)
                if (gx >= 0 && gx < (ssize_t)canvas->width &&
                    gy >= 0 && gy < (ssize_t)canvas->height) {
                    
                    color_t pixel = s->pixels[ly * s->width + lx];
                    
                    // SPEC: alpha == 0 means fully transparent so we do not write to the frame
                    if ((pixel >> 24) != 0) {
                        size_t canvas_idx = (size_t)gy * canvas->width + (size_t)gx;
                        // SPEC: Set final alpha to 0xFF
                        frame_pixels[canvas_idx] = pixel | 0xFF000000;
                    }
                }
            }
        }
        curr = curr->next;
    }
}


// Optional extension
void animate_set_animation_function(struct sprite_placement* sprite_placement,
                                   animate_fn fn, void* priv) {
    // reserved for future use
    (void)sprite_placement;
    (void)fn;
    (void)priv;
}

