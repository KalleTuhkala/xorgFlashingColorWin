// Header Include Macros
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <X11/Xlib.h>



// Define Macros
// Screen dimensions
#define antis_SCR_W 1000
#define antis_SCR_H 1000



// Structures
// RGB Pixel structure
typedef struct {
	uint8_t r, g, b;
} antis_RGB_Pixel;

// Vector2 structure
typedef struct {
	int x, y;
} antis_Vec2;

// Screen structure
typedef struct {
	antis_Vec2 size;
	antis_RGB_Pixel* pixels;
} antis_Screen; 


unsigned long getXRGB(int r, int g, int b) {
	return b + (g<<8) + (r<<16); 
}

// Main function
int main(void) {			
	// Init a Display connection from $DISPLAY
	Display* disp;
	disp = XOpenDisplay(NULL);
	// error check disp
	if (disp == NULL) {
		fprintf(stderr, "Error: Couldn't init display\n");
		return -1;	
	}

	// Init the main window
	Window win;
	win = XCreateSimpleWindow(disp, RootWindow(disp, 0), 0, 0,
														antis_SCR_W, antis_SCR_H, 2,
														BlackPixel(disp, 0),
														WhitePixel(disp, 0));
	// Map the window
	XMapWindow(disp, win);
	
	// Init a Graphics Context
	GC gc;
	XGCValues values = {.cap_style = CapButt, .join_style = JoinBevel};
	unsigned long valuemask =	GCCapStyle | GCJoinStyle;
	gc = XCreateGC(disp, win, valuemask, &values);
	if (gc < 0) {
		fprintf(stderr, "Error: Couldn't init X GC\n");
		return -1;
	}

	// Init a test Screen
	antis_Screen scr;
	scr.size.x = antis_SCR_W;
	scr.size.y = antis_SCR_H;
	scr.pixels = calloc((scr.size.x * scr.size.y), sizeof(antis_RGB_Pixel));
	// Error check scr.size
	if (scr.pixels == NULL) {
		fprintf(stderr, "Error: Couldn't init screen pixel array\n");
		return -1;	
	} 

	// Infinite Render Loop
	for (;;) {
		// Get the screen
		// Init a pixel array for the current operation
		for(int i = 0; i < scr.size.x * scr.size.y; i++) {	
			scr.pixels[i].r += 32; 
			scr.pixels[i].b += 8;
			scr.pixels[i].g += 4; 
		}
		// Draw current screen
		for (int i = 0; i < scr.size.y; i++) {
				for(int j = 0; j < scr.size.x; j++) {
					int offset = (i * scr.size.x + j);
					XSetForeground(disp, gc, getXRGB(scr.pixels[offset].r, scr.pixels[offset].g, scr.pixels[offset].b));
					XDrawPoint(disp, win, gc, i, j);	
			}
		}
	}
	// XSync
	XSync(disp, false);

	// Sleep for 4 seconds
	sleep(4);
	
	// Deinit
	// Close X Display
	XCloseDisplay(disp);
	
	return 0;

}
