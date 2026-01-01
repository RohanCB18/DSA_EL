#include <stdio.h>
#include "simulation.h"
#include "station.h"
#include "bus.h"
#include "events.h"

#define STATIONS 4

Station stations[STATIONS] = {
    {0, "S1", 0, 0},
    {1, "S2", 0, 0},
    {2, "S3", 0, 0},
    {3, "S4", 0, 0}
};

void start_simulation() {
    int routeLen;
    int route[MAX_ROUTE];

    printf("Enter route length: ");
    scanf("%d", &routeLen);

    printf("Enter route (station indices): ");
    for (int i = 0; i < routeLen; i++)
        scanf("%d", &route[i]);

    // Take passenger input ONCE
    for (int i = 0; i < STATIONS; i++) {
        printf("Station %s (+ -): ", stations[i].name);
        scanf("%d %d", &stations[i].waiting, &stations[i].drop);
    }

    // Two buses on same route
    Bus bus1 = {1, {0}, routeLen, 0, 0};
    Bus bus2 = {2, {0}, routeLen, 0, 0};

    for (int i = 0; i < routeLen; i++) {
        bus1.route[i] = route[i];
        bus2.route[i] = route[i];
    }

    int step = 0;

    while (bus1.currentIndex < routeLen ||
           bus2.currentIndex < routeLen) {

        // BUS 1 (fast)
        if (bus1.currentIndex < routeLen) {
            int sid = bus1.route[bus1.currentIndex];
            Station *s = &stations[sid];

            bus1.passengers += s->waiting;
            bus1.passengers -= s->drop;
            if (bus1.passengers < 0) bus1.passengers = 0;

            s->waiting -= s->drop;
            if (s->waiting < 0) s->waiting = 0;

            emit_event(step, bus1.busId, s->name,
                       s->waiting, bus1.passengers);

            bus1.currentIndex++;
            step++;
        }

        // BUS 2 (slower – lags behind)
        if (bus2.currentIndex < routeLen && step % 2 == 0) {
            int sid = bus2.route[bus2.currentIndex];
            Station *s = &stations[sid];

            bus2.passengers += s->waiting;
            bus2.passengers -= s->drop;
            if (bus2.passengers < 0) bus2.passengers = 0;

            s->waiting -= s->drop;
            if (s->waiting < 0) s->waiting = 0;

            emit_event(step, bus2.busId, s->name,
                       s->waiting, bus2.passengers);

            bus2.currentIndex++;
            step++;
        }
    }

    printf("\nSIMULATION FINISHED\n");
}
