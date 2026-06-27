CC = gcc
CFLAGS = -Wall -Wextra -std=c99

buildingTest: buildingTest.o buildingPlan.o
	$(CC) $(CFLAGS) -o buildingTest buildingTest.o buildingPlan.o

buildingTest.o: buildingTest.c building.h
	$(CC) $(CFLAGS) -c buildingTest.c

buildingPlan.o: buildingPlan.c building.h
	$(CC) $(CFLAGS) -c buildingPlan.c

clean:
	rm -f *.o buildingTest