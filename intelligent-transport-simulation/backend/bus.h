#ifndef BUS_HEADER_H
#define BUS_HEADER_H

#define MAX_ROUTE 4

typedef struct {
    int busId;
    int route[MAX_ROUTE];
    int routeLength;
    int currentIndex;
    int passengers;
} Bus;

#endif
