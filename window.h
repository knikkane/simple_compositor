#ifndef WINDOW_H
#define WINDOW_H

#include <stdbool.h>

/**
 * Basic window management functions
 */
void* create_main_window(int width, int height);
bool should_close_window(void* window);
void poll_window_events(void);
void swap_window_buffers(void* window);
void destroy_main_window(void* window);

#endif /* WINDOW_H */
