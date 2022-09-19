#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <Windows.h>
#include <time.h>
#include <math.h>

#include "vector_2_float.h"
#include "vector_2_size.h"

#define SIZE_CONSTANT(t_value) ((size_t)t_value) 

#define SCREEN_SIZE_X SIZE_CONSTANT(50) 
#define SCREEN_SIZE_Y SIZE_CONSTANT(50)

#define CIRCLE_RADIUS SIZE_CONSTANT(SCREEN_SIZE_Y / SIZE_CONSTANT(8)) 
#define CIRCLE_SPAWN_RATE_MS 1500

#define GRAVITY_RATE_MS 250

typedef bool *const *const screen_buffer_t;

void screen_simulate_gravity(screen_buffer_t t_screen_buffer) {
    for (size_t y = 1; y < SCREEN_SIZE_Y; y++) {
        for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
            if ((t_screen_buffer[x][y]) && !(t_screen_buffer[x][y - 1])) {
                t_screen_buffer[x][y] = false;
                t_screen_buffer[x][y - 1] = true;
            }
        }
    }
}

bool is_position_in_circle(vector_2_size_t t_position, vector_2_size_t t_center, size_t t_radius) {
    const vector_2_float_t position = { 
        t_position.x, 
        t_position.y 
    };

    const vector_2_float_t center = { 
        t_center.x, 
        t_center.y 
    };

    const float radius = t_radius;

    return vector_2_float_distance(position, center) <= radius;
}

void screen_toggle_random_circle(screen_buffer_t t_screen_buffer) {
    const vector_2_size_t center = { 
        rand() % SCREEN_SIZE_X,
        rand() % SCREEN_SIZE_Y,
    };

    const vector_2_size_t min = {
        center.x - CIRCLE_RADIUS,
        center.y - CIRCLE_RADIUS,
    };

    const vector_2_size_t max = {
        center.x + CIRCLE_RADIUS,
        center.y + CIRCLE_RADIUS,
    };

    for (size_t x = min.x; (x < max.x) && (x < SCREEN_SIZE_X); x++) {
        for (size_t y = min.y; (y < max.y) && (y < SCREEN_SIZE_Y); y++) { 
            const vector_2_size_t position = { x, y };
            if (is_position_in_circle(position, center, CIRCLE_RADIUS))
                t_screen_buffer[x][y] = !(t_screen_buffer[x][y]);
        }
    }
}

void screen_toggle_bottom_half(screen_buffer_t t_screen_buffer) {
    for (size_t y = 0; y < (SCREEN_SIZE_Y / 2); y++) {
        for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
            t_screen_buffer[x][y] = !(t_screen_buffer[x][y]);
        }
    }
}

void screen_print(screen_buffer_t t_screen_buffer) {
    printf("\n");

    for (size_t y = 0; y < SCREEN_SIZE_Y; y++) {
        for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
            printf("%s ", (t_screen_buffer[x][SCREEN_SIZE_Y - 1 - y]) ? "@" : ".");
        }
        printf("\n");
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    bool **screen_buffer = malloc(SCREEN_SIZE_X * sizeof(bool*));
    for (size_t x = 0; x < SCREEN_SIZE_X; x++) {
        screen_buffer[x] = calloc(SCREEN_SIZE_Y, sizeof(bool));
    }

    HANDLE std_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO console_screen_buffer_info;
    GetConsoleScreenBufferInfo(std_handle, &console_screen_buffer_info);

    srand(time(NULL));

    clock_t clock_before = clock();

    int circle_spawn_timer_ms = 0;
    int gravity_timer_ms = 0;

    screen_toggle_bottom_half(screen_buffer);
    while (true) {
        SetConsoleCursorPosition(std_handle, console_screen_buffer_info.dwCursorPosition);
        screen_print(screen_buffer);

        const clock_t clock_now = clock();
        clock_t clock_difference = clock_now - clock_before;
        int difference_ms = clock_difference * 1000 / CLOCKS_PER_SEC;
        clock_before = clock_now;

        circle_spawn_timer_ms += difference_ms;
        if (circle_spawn_timer_ms >= CIRCLE_SPAWN_RATE_MS) {
            circle_spawn_timer_ms = 0;
            screen_toggle_random_circle(screen_buffer);
        }

        gravity_timer_ms += difference_ms;
        if (gravity_timer_ms >= GRAVITY_RATE_MS) {
            gravity_timer_ms = 0;
            screen_simulate_gravity(screen_buffer);
        }
    }
}
