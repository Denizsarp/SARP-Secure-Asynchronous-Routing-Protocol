
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stddef.h>
#include <node.h>
#include "ui.h"

#define WIDTH 64
#define HEIGHT 32
#define FRAME_COUNT 144
#define PI 3.14159265358979323846

typedef struct {
    double lon;
    double lat;
} GeoPoint;

typedef struct {
    const GeoPoint *points;
    size_t count;
} Polygon;

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* NORTH AMERICA */
static const GeoPoint north_america[] = {
    {-168,65}, {-160,72}, {-145,73}, {-135,70},
    {-128,63}, {-125,55}, {-130,50}, {-124,43},
    {-117,32}, {-110,25}, {-103,20}, {-97,17},
    {-91,18}, {-86,21}, {-82,25}, {-80,30},
    {-75,36}, {-68,44}, {-60,50}, {-58,56},
    {-65,60}, {-78,63}, {-95,68}, {-112,72},
    {-130,72}, {-150,69}
};

/* SOUTH AMERICA */
static const GeoPoint south_america[] = {
    {-81,12}, {-75,10}, {-70,12}, {-62,10},
    {-55,5}, {-48,-2}, {-47,-10}, {-50,-18},
    {-54,-27}, {-58,-36}, {-65,-48}, {-72,-55},
    {-76,-48}, {-73,-35}, {-78,-20}, {-80,-5}
};

/* GREENLAND */
static const GeoPoint greenland[] = {
    {-53,83}, {-35,82}, {-20,78}, {-25,68},
    {-40,59}, {-52,60}, {-62,69}
};

/* EUROPE AND ASIA */
static const GeoPoint eurasia[] = {
    {-10,36}, {-10,44}, {-5,48}, {0,51},
    {5,55}, {14,55}, {20,60}, {30,60},
    {40,56}, {50,58}, {60,62}, {70,68},
    {85,72}, {100,74}, {115,70}, {130,66},
    {145,60}, {160,60}, {170,55}, {165,48},
    {150,45}, {140,42}, {132,38}, {125,35},
    {120,30}, {116,24}, {112,20}, {108,15},
    {103,10}, {100,5}, {95,8}, {90,15},
    {85,22}, {76,28}, {68,25}, {60,30},
    {50,28}, {45,35}, {35,37}, {30,42},
    {20,40}, {15,37}, {5,36}
};

/* AFRICA */
static const GeoPoint africa[] = {
    {-17,35}, {-5,37}, {10,35}, {25,32},
    {33,25}, {40,12}, {50,10}, {45,-12},
    {40,-20}, {35,-30}, {25,-35}, {18,-34},
    {10,-28}, {7,-15}, {2,-5}, {-5,5},
    {-15,15}, {-17,25}
};

/* ARABIAN PENINSULA */
static const GeoPoint arabia[] = {
    {34,31}, {42,30}, {52,20}, {50,12},
    {43,12}, {38,16}, {34,24}
};

/* INDIA */
static const GeoPoint india[] = {
    {68,25}, {78,30}, {88,25}, {90,18},
    {85,7}, {78,5}, {73,15}
};

/* JAPAN */
static const GeoPoint japan[] = {
    {130,33}, {135,36}, {140,42},
    {145,44}, {143,36}, {138,32}
};

/* SOUTHEAST ASIA */
static const GeoPoint southeast_asia[] = {
    {95,20}, {105,22}, {115,18}, {120,10},
    {115,0}, {110,-7}, {104,-5}, {100,5}
};

/* INDONESIA */
static const GeoPoint indonesia[] = {
    {95,5}, {108,7}, {115,0}, {110,-8},
    {102,-8}, {96,-3}
};

/* AUSTRALIA */
static const GeoPoint australia[] = {
    {113,-11}, {125,-10}, {135,-12},
    {145,-16}, {153,-25}, {150,-35},
    {140,-39}, {130,-35}, {120,-34},
    {114,-25}, {112,-18}
};

/* MADAGASCAR */
static const GeoPoint madagascar[] = {
    {48,-13}, {50,-16}, {49,-25},
    {46,-26}, {44,-18}
};

/* ANTARCTICA */
static const GeoPoint antarctica[] = {
    {-180,-68}, {-150,-70}, {-120,-72},
    {-90,-70}, {-60,-72}, {-30,-70},
    {0,-72}, {30,-70}, {60,-72},
    {90,-70}, {120,-71}, {150,-68},
    {180,-70}, {180,-90}, {-180,-90}
};

static const Polygon landmasses[] = {
    {north_america, COUNT(north_america)},
    {south_america, COUNT(south_america)},
    {greenland, COUNT(greenland)},
    {eurasia, COUNT(eurasia)},
    {africa, COUNT(africa)},
    {arabia, COUNT(arabia)},
    {india, COUNT(india)},
    {japan, COUNT(japan)},
    {southeast_asia, COUNT(southeast_asia)},
    {indonesia, COUNT(indonesia)},
    {australia, COUNT(australia)},
    {madagascar, COUNT(madagascar)},
    {antarctica, COUNT(antarctica)}
};

/* Check whether a geographic point is on land */
static int is_land(double lon, double lat) {

    for (size_t p = 0; p < COUNT(landmasses); p++) {

        const GeoPoint *points = landmasses[p].points;
        size_t count = landmasses[p].count;

        int inside = 0;

        for (size_t i = 0, j = count - 1; i < count; j = i++) {

            double xi = points[i].lon;
            double yi = points[i].lat;

            double xj = points[j].lon;
            double yj = points[j].lat;

            if (((yi > lat) != (yj > lat)) &&
                (lon < (xj - xi) * (lat - yi) /
                (yj - yi) + xi)) {

                inside = !inside;
            }
        }

        if (inside)
            return 1;
    }

    return 0;
}

/* Normalize longitude */
static double normalize_lon(double lon) {

    while (lon > 180.0)
        lon -= 360.0;

    while (lon < -180.0)
        lon += 360.0;

    return lon;
}

/* Render one frame */
static void render_globe(double rotation) {

    const double center_x = (WIDTH - 1) / 2.0;
    const double center_y = (HEIGHT - 1) / 2.0;

    printf("\033[3;1H");

    for (int y = 0; y < HEIGHT; y++) {

        for (int x = 0; x < WIDTH; x++) {

            double sx = (x - center_x) / center_x;
            double sy = (center_y - y) / center_y;

            double radius = sx * sx + sy * sy;

            if (radius > 1.0) {
                printf(" ");
                continue;
            }

            double z = sqrt(1.0 - radius);

            double lat = asin(sy) * 180.0 / PI;

            double lon = atan2(sx, z) * 180.0 / PI;

            lon = normalize_lon(lon + rotation * 180.0 / PI);

            int land = is_land(lon, lat);

            /* Green land, gray oceans */
            int color = land ? 10 : 245;

            printf("\033[38;5;%dm#\033[0m", color);
        }

        printf("\n");
    }

    fflush(stdout);
}

/* Infinite rotating Earth animation */
void globe_animation(int frame) {
    double rotation = 2.0 * PI * frame / FRAME_COUNT;

    render_globe(rotation);
}


//wrapper function for globe_animation()

void *globe_work(void *arg){
    Node *node = (Node *)arg;

    const struct timespec delay = {
    .tv_sec = 0,
    .tv_nsec = 100000000
    };

    int frame = 0;

    atomic_bool *running_ptr = &node->running;


    while(atomic_load(running_ptr)){
        pthread_mutex_lock(&ui_mutex);

        globe_animation(frame);

        pthread_mutex_unlock(&ui_mutex);
        
        frame = (frame + 1) % FRAME_COUNT;

    }
    

    return NULL;
}
