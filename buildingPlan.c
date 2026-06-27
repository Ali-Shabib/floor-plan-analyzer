#include <stdio.h>
#include <stdlib.h>
#include "building.h"

static Door *getDoor(FloorPlan *fp, int r, int c)
{
    for (int i = 0; i < fp->numDoors; i++)
        if (fp->doors[i].row == r && fp->doors[i].col == c)
            return &fp->doors[i];
    return NULL;
}

static void traceRoom(Building *b, int floor, int r, int c, Room *room)
{
    FloorPlan *fp = &b->floors[floor];

    if (r < 0 || r >= HEIGHT || c < 0 || c >= WIDTH)
        return;

    char cell = fp->grid[r][c];

    if (cell == '1' || cell == 'v')
        return;

    if (cell == '2')
    {
        Door *d = getDoor(fp, r, c);

        if (d)
        {
            room->numDoors++;

            if (d->openFromRoom == NULL)
                d->openFromRoom = room;
            else if (d->openToRoom == NULL)
                d->openToRoom = room;
        }

        return;
    }

    if (cell == '0')
    {
        fp->grid[r][c] = 'v';
        room->size++;

        traceRoom(b, floor, r + 1, c, room);
        traceRoom(b, floor, r - 1, c, room);
        traceRoom(b, floor, r, c + 1, room);
        traceRoom(b, floor, r, c - 1, room);
    }
}

void findDoors(FloorPlan *fp)
{
    int count = 0;

    for (int r = 0; r < HEIGHT; r++)
        for (int c = 0; c < WIDTH; c++)
            if (fp->grid[r][c] == '2')
                count++;

    fp->numDoors = count;
    fp->doors = malloc(sizeof(Door) * count);

    int i = 0;

    for (int r = 0; r < HEIGHT; r++)
    {
        for (int c = 0; c < WIDTH; c++)
        {
            if (fp->grid[r][c] == '2')
            {
                fp->doors[i].row = r;
                fp->doors[i].col = c;
                fp->doors[i].openFromRoom = NULL;
                fp->doors[i].openToRoom = NULL;
                i++;
            }
        }
    }
}

void findRooms(Building *b, int floor)
{
    FloorPlan *fp = &b->floors[floor];

    for (int r = 0; r < HEIGHT; r++)
    {
        for (int c = 0; c < WIDTH; c++)
        {
            if (fp->grid[r][c] == '0')
            {
                Room *room = malloc(sizeof(Room));

                room->floor = floor;
                room->size = 0;
                room->numDoors = 0;

                room->nextRoom = fp->roomList;
                fp->roomList = room;

                traceRoom(b, floor, r, c, room);
            }
        }
    }
}

static void addRoom(Room **list, Room *r)
{
    r->nextRoom = *list;
    *list = r;
}

void sortRooms(Building *b)
{
    for (int f = 0; f < NUM_FLOORS; f++)
    {
        Room *cur = b->floors[f].roomList;

        while (cur)
        {
            Room *next = cur->nextRoom;

            if (cur->size <= 6)
                addRoom(&b->storageRooms, cur);

            else if (cur->numDoors == 1)
                addRoom(&b->offices, cur);

            else if (cur->numDoors >= 4)
                addRoom(&b->hallways, cur);

            else if (cur->size >= 30)
                addRoom(&b->labs, cur);

            else
                addRoom(&b->meetingRooms, cur);

            cur = next;
        }

        b->floors[f].roomList = NULL;
    }
}

void printRoomList(Room *list, char *label)
{
    Room *cur = list;

    while (cur)
    {
        printf("%s - Floor %d - %d sq ft - %d doors\n",
               label,
               cur->floor,
               cur->size * 4,
               cur->numDoors);

        cur = cur->nextRoom;
    }
}

void freeEverything(Building *b)
{
    Room *lists[5] =
    {
        b->offices,
        b->meetingRooms,
        b->labs,
        b->hallways,
        b->storageRooms
    };

    for (int i = 0; i < 5; i++)
    {
        Room *cur = lists[i];

        while (cur)
        {
            Room *tmp = cur;
            cur = cur->nextRoom;
            free(tmp);
        }
    }

    for (int f = 0; f < NUM_FLOORS; f++)
        free(b->floors[f].doors);
}