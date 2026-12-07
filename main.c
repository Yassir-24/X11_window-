#include <stdio.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <unistd.h>
#include <stdbool.h>

#define SCREEN_NUMBER 0
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define WINDOW_BORDER_WIDTH 10

int main(void){
	// opening the monitor(?) and connecting to the x server... maybe?
	Display *display = XOpenDisplay(NULL);

	// it actually works lol returns monitor width and height
	int width = XDisplayWidth(display, SCREEN_NUMBER);
	int height = XDisplayHeight(display, SCREEN_NUMBER);
	printf("display width : %d\n",width);
	printf("display height : %d\n",height);

	// now trying to create a window
	Window root_window = XRootWindow(display, SCREEN_NUMBER);
	
	// depth of the window, IDK what this is but i think is needed :)
	// after more research i think its how wide is the physical screen, mine is 24 inches
	int depth = DefaultDepth(display, SCREEN_NUMBER);
	// this what actually make the window appear
	Window window = XCreateSimpleWindow(display, root_window, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_BORDER_WIDTH, 1, InputOutput);
	/*
	// just checking the attributes
	XWindowAttributes attr_window;
	XGetWindowAttributes(display, window, &attr_window);	
	printf("window width : %d\n",attr_window.width);
	printf("window depth : %d\n",attr_window.depth);
	*/

	XMapWindow(display, window);
	XFlush(display);

	bool window_is_open = true;

	while(window_is_open){
		XEvent *event;
		XCheckWindowEvent(display, window, KeyPressMask, event);
		if(event->type == KeyPress){
			XDestroyWindow(display,window);
			window_is_open = false;
		}
	}

	return 0;
}
