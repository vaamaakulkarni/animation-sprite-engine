#include "animate.h"


#include <stdio.h>
#include <stdlib.h>


struct sprite {
   size_t width;
   size_t height;
   color_t *pixels;
   size_t ref_count;
};


struct sprite_placement {
   struct sprite *sprite;
   struct canvas *canvas;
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
   size_t width;
   size_t height;
   color_t background_color;


   struct sprite_placement *head;
   struct sprite_placement *tail;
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


   c->head = NULL;
   c->tail = NULL;


   return c;
}
// we store the sprites in an array, in our memory. But then on the canvas we are using
//a doubly linked list for insertion and deletion.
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
   // to find where the pixels begin
   fseek(fp, header.pixel_offset, SEEK_SET);


   // create the struct box by itself:
   struct sprite *s = malloc(sizeof(struct sprite));
   if (s==NULL){
       fclose(fp);
       return NULL;
   }


   // the dimensions extracted
   s -> width = bh5.bV5Width;
   s -> height = bh5.bV5Height;
   s -> ref_count = 0;
   s -> pixels = malloc((s-> width * s -> height*sizeof(color_t)));
   if (s-> pixels == NULL){
       free(s);
       fclose(fp);
       return NULL;
       }




   fseek(fp, header.pixel_offset, SEEK_SET); // get to where the pixels are in the header
   fread(s -> pixels, sizeof(color_t), s->width * s-> height, fp); // going into the memory allocated,
   fclose(fp);
   return s;


}


// So we know that the circle is filled only. we have to malloc size of shape structure, i.e circle.
struct sprite* animate_create_circle(size_t radius, color_t c, bool filled) {


   // have to define the dimesions, the total width and height based on the radius. where we store the circle sprite. So essentially need the diameter


   size_t totalWidth = (2*radius) +1 ;
   size_t totalHeight = (2*radius) +1;




   // create struct sprite to store the circle.
   struct sprite* circle = malloc(sizeof(struct sprite));
   if (circle == NULL){
       return NULL;
   }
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
           if (x*x + y*y <= radius*radius){
               // if true we shade that location in the color
              int index = (col * circle -> width) + row;
              circle -> pixels[index] = c;
           }
           else{
               int index = (col * circle -> width) + row;
                circle -> pixels[index] = 0;
           }
          
       }
   }
   return circle;


}


struct sprite* animate_create_rectangle(size_t width, size_t height,
                                       color_t c, bool filled){
   // first need to calculate area
   size_t area = width * height;
   // create a struct sprite to store the rectangle "sprite"
   struct sprite* rectangle = malloc(sizeof(struct sprite));
   if (rectangle == NULL){
       return NULL;
   }
   // for this struct space, we want to store this rectangle in it. first initiliasing all this specifics rectangle height, width, color, if filled and area.
   rectangle -> width = width;
   rectangle -> height = height;
   rectangle -> ref_count = 0;


   rectangle -> pixels = malloc(width * height * sizeof(color_t));
       if (rectangle->pixels == NULL){
           free(rectangle);
           return NULL;
       }
  


   // have to paint the edges.
   for(size_t i=0; i< height ; i++){
       for(size_t j=0; j < width ; j++){
           size_t index = ( i * width) + j;
           if( filled == true){
               rectangle -> pixels[index] = c;
           }
           else{
               if(i == 0 || j == 0 || i == height -1 || j == width -1){
                   rectangle -> pixels[index] = c;
               }
               else{
                   rectangle ->pixels[index] = 0x00000000;
               }
           }
       }
   }
   return rectangle;
} 

bool animate_destroy_sprite(struct sprite* sprite) {
    if (sprite == NULL) {
        return false;
    }

    // Only decrement if there is a count to decrement
    if (sprite->ref_count > 0) {
        sprite->ref_count--;
    }

    // Only free when NO ONE is using it anymore
    if (sprite->ref_count == 0) {
        if (sprite->pixels != NULL) {
            free(sprite->pixels);
        }
        free(sprite);
    }

    return true; // Success: either freed or count decreased
}


// bool animate_destroy_sprite(struct sprite* sprite) {
//    if (sprite == NULL){
//        return false;
//    }
//    sprite->ref_count --;
//    if(sprite->ref_count <= 0){
//        if(sprite->pixels != NULL){
//            free(sprite->pixels);
//        }
//        free(sprite);
//    }
//    return true;
// }
//This is where we are placing a sprite on a canvas. When we call this, return pointer, where we move
//that specific pointer so its O(1)
struct sprite_placement* animate_place_sprite(struct canvas* canvas,
                                             struct sprite* sprite,
                                             ssize_t x, ssize_t y) {
   // reserve new memory for the new struct sprite_placement
   struct sprite_placement* p = malloc(sizeof(struct sprite_placement));
   if(p == NULL){
       return NULL;
   }
   p->canvas = canvas;// which canvas is it being placed
   p->sprite = sprite; // which sprite is it wearing


   sprite -> ref_count ++; // to let me know that the sprite is currently being used. cannot delete


   p-> x = x;
   p -> y = y;
   p->vx = 0;
   p-> vy = 0;
   p-> ax = 0;
   p-> ay=0;


   p-> next = NULL;
   p-> prev = canvas -> tail;


   if(canvas-> head == NULL){
   canvas->head = p;
   canvas-> tail = p;
   }
   else{
       canvas->tail->next = p;
       canvas -> tail = p;
   }




   return p;


}


void animate_placement_up(struct sprite_placement* sprite_placement){
   // TODO COMP9017
}


void animate_placement_down(struct sprite_placement* sprite_placement){
   // TODO COMP9017
}


void animate_placement_top(struct sprite_placement* sprite_placement){
   // TODO
}


void animate_placement_bottom(struct sprite_placement* sprite_placement){
   // TODO
}


// void animate_destroy_placement(struct sprite_placement* sprite_placement){
//    // TODO
// }
void animate_destroy_placement(struct sprite_placement* p) {
    if (!p) return;
    
    // 1. Tell the sprite one less placement is using it
    if (p->sprite) {
        animate_destroy_sprite(p->sprite);
    }
    
    // 2. Unlink from the linked list
    if (p->prev) p->prev->next = p->next;
    if (p->next) p->next->prev = p->prev;
    if (p->canvas->head == p) p->canvas->head = p->next;
    if (p->canvas->tail == p) p->canvas->tail = p->prev;

    free(p);
}


void animate_set_animation_params(struct sprite_placement* sprite_placement,
                                 ssize_t vx, ssize_t vy,
                                 ssize_t ax, ssize_t ay){
   // TODO
}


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


size_t animate_frame_size_bytes(struct canvas* canvas){
if (canvas == NULL) {
       return 0;
   }
   // Width * Height = Total Pixels
   // Total Pixels * sizeof(color_t) = Total Bytes
   return canvas->width * canvas->height * sizeof(color_t);
}

void animate_generate_frame(const struct canvas* canvas, size_t frame,
                           size_t frame_rate, void* buf) {
   if (canvas == NULL || buf == NULL) return;

   color_t* pixel_buf = (color_t*)buf;
   color_t bg = (canvas->background_color & 0x00FFFFFF) | 0xFF000000;

   // 1. Fill background
   for (size_t i = 0; i < canvas->width * canvas->height; i++) {
       pixel_buf[i] = bg;
   }

   // 2. Draw Sprites
   struct sprite_placement* curr = canvas->head;
   while (curr != NULL) {
       struct sprite* s = curr->sprite;
       for (size_t row = 0; row < s->height; row++) {
           for (size_t col = 0; col < s->width; col++) {
               // Calculate where this sprite pixel lands on the canvas
               ssize_t canvas_x = curr->x + col;
               ssize_t canvas_y = curr->y + row;

               // Boundary check: Only draw if within canvas limits
               if (canvas_x >= 0 && canvas_x < (ssize_t)canvas->width &&
                   canvas_y >= 0 && canvas_y < (ssize_t)canvas->height) {
                   
                   color_t pixel = s->pixels[row * s->width + col];
                   
                   // Only draw if pixel is not fully transparent (Alpha != 0)
                   if ((pixel >> 24) != 0) {
                       pixel_buf[canvas_y * canvas->width + canvas_x] = pixel;
                   }
               }
           }
       }
       curr = curr->next;
   }
}

// void animate_generate_frame(const struct canvas* canvas, size_t frame,
//                            size_t frame_rate, void* buf) {
// if (canvas == NULL || buf == NULL) {
//        return;
//    }


//    // 1. Cast the buffer to our pixel type
//    color_t* pixel_buf = (color_t*)buf;
//    size_t total_pixels = canvas->width * canvas->height;


//    // 2. The Paint Bucket: Fill the buffer with the background color
//    // NOTE: The brief/test implies background should have Alpha forced to 0xFF
//    color_t bg = (canvas->background_color & 0x00FFFFFF) | 0xFF000000;


//    for (size_t i = 0; i < total_pixels; i++) {
//        pixel_buf[i] = bg;
//    }


//    // 3. (Later, you will loop through placements here to draw sprites)
// }


// Optional extension
void animate_set_animation_function(struct sprite_placement* sprite_placement,
                                   animate_fn, void* priv) {
}


