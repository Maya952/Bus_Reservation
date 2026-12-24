#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>                // gives us printf and scanf
#include<string.h>
struct bus {                      // the empty bus form
    int bus_no;
    char destination[50];
    int time;
    int seats[5][4];
    char line[10][50];   // room for 10 names
    int waiting;         // how many are waiting now
};
struct Booking {
    int id;
    char name[50];
    int bus_no;
    int seatNumber;
};

struct Booking tickets[60];   // the notebook: 3 buses x 20 seats
int ticketCount = 0;          // how many tickets we have
int nextID = 1;               // number for the next ticket

void addTicket(int busNumber, int seat)
{
    tickets[ticketCount].id = nextID;
    printf("Passenger name: ");
    scanf(" %s", tickets[ticketCount].name);
    tickets[ticketCount].bus_no = busNumber;
    tickets[ticketCount].seatNumber = seat;

    printf("Ticket ID: %d\n", nextID);
    nextID++;
    ticketCount++;
}
void showSeats(struct bus b)          // a function: one named job
{
    printf("\nBus %d to %s at %d:00\n", b.bus_no, b.destination, b.time);
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 4; j++)
            printf("%d ", b.seats[i][j]);
        printf("\n");
    }
}
void joinQueue(struct bus buses[], int k)
{
    if (buses[k].waiting == 10) { printf("Line is full\n"); return; }

    printf("Bus is full. Name for waiting line: ");
    scanf(" %s", buses[k].line[buses[k].waiting]);
    buses[k].waiting++;
}
void serveQueue(struct bus buses[], int k, int seat)
{
    if (buses[k].waiting == 0) return;          // nobody waiting

    int now;
    printf("Current hour (0-23)? ");
    scanf("%d", &now);
    if (buses[k].time - now < 3) { printf("Too late, seat stays free\n"); return; }

    tickets[ticketCount].id = nextID;                      // write her ticket
    strcpy(tickets[ticketCount].name, buses[k].line[0]);   // FIRST in line
    tickets[ticketCount].bus_no = buses[k].bus_no;
    tickets[ticketCount].seatNumber = seat;
    printf("%s got seat %d, Ticket ID %d\n", buses[k].line[0], seat, nextID);
    nextID++;
    ticketCount++;
    buses[k].seats[(seat - 1) / 4][(seat - 1) % 4] = 1;    // taken again

    for (int j = 0; j < buses[k].waiting - 1; j++)         // all step forward
        strcpy(buses[k].line[j], buses[k].line[j + 1]);
    buses[k].waiting--;
}
void bookTicket(struct bus buses[])
{
    int number;
    printf("Which bus number? ");
    scanf("%d", &number);

    for (int k = 0; k < 3; k++)                 // look at each bus
        if (buses[k].bus_no == number)          // is this the one?
        {
            for (int i = 0; i < 5; i++)         // each row
                for (int j = 0; j < 4; j++)     // each seat
                    if (buses[k].seats[i][j] == 0)   // free?
                    {
                        buses[k].seats[i][j] = 1;    // take it
                        printf("Booked seat %d\n", i * 4 + j + 1);
                        addTicket(number, i * 4 + j + 1);
                        return;                      // done, leave
                    }
            joinQueue(buses, k);
            return;
        }
    printf("No such bus\n");
}
void searchTicket()
{
    int id;
    printf("Ticket ID? ");
    scanf("%d", &id);

    for (int i = 0; i < ticketCount; i++)     // line by line
        if (tickets[i].id == id)             // is this the one?
        {
            printf("%s, bus %d, seat %d\n", tickets[i].name,
                tickets[i].bus_no, tickets[i].seatNumber);
            return;                           // found, stop
        }
    printf("Not found\n");
}
void cancelTicket(struct bus buses[])
{
    int id;
    printf("Ticket ID to cancel? ");
    scanf("%d", &id);

    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].id == id)
        {
            int s = tickets[i].seatNumber - 1;
            int number = tickets[i].bus_no;       // remember the bus

            for (int j = i; j < ticketCount - 1; j++)
                tickets[j] = tickets[j + 1];
            ticketCount--;
            printf("Cancelled\n");

            for (int k = 0; k < 3; k++)
                if (buses[k].bus_no == number)
                {
                    buses[k].seats[s / 4][s % 4] = 0;   // free the seat
                    serveQueue(buses, k, s + 1);        // ask the line
                }
            return;
        }
    printf("Not found\n");
}
void sortTickets()
{
    for (int i = 0; i < ticketCount - 1; i++)
        for (int j = 0; j < ticketCount - 1 - i; j++)
            if (tickets[j].bus_no > tickets[j + 1].bus_no)  
            {
                struct Booking temp = tickets[j];                    // swap them
                tickets[j] = tickets[j + 1];
                tickets[j + 1] = temp;
            }

    for (int i = 0; i < ticketCount; i++)
        printf("seat %d: %s, bus %d, ID %d\n", tickets[i].seatNumber,
            tickets[i].name, tickets[i].bus_no, tickets[i].id);
}
void saveData(struct bus buses[])
{
    FILE* f;
    f = fopen("tickets.txt", "w");
    if (f != NULL) {
        fprintf(f, "%d %d\n", nextID, ticketCount);
        for (int i = 0; i < ticketCount; i++)
            fprintf(f, "%s %d %d %d\n", tickets[i].name, tickets[i].bus_no,
                tickets[i].seatNumber, tickets[i].id);
        for (int k = 0; k < 3; k++) {
            fprintf(f, "%d\n", buses[k].waiting);
            for (int j = 0; j < buses[k].waiting; j++)
                fprintf(f, "%s\n", buses[k].line[j]);
        }
        fclose(f);
    }
    else printf("Cannot open file for writing\n");
}

void loadData(struct bus buses[])
{
    FILE* f;
    f = fopen("tickets.txt", "r");
    if (f != NULL) {
        fscanf(f, "%d %d", &nextID, &ticketCount);
        for (int i = 0; i < ticketCount; i++) {
            fscanf(f, "%s %d %d %d", tickets[i].name, &tickets[i].bus_no,
                &tickets[i].seatNumber, &tickets[i].id);
            int s = tickets[i].seatNumber - 1;
            for (int k = 0; k < 3; k++)
                if (buses[k].bus_no == tickets[i].bus_no)
                    buses[k].seats[s / 4][s % 4] = 1;
        }
        for (int k = 0; k < 3; k++) {
            fscanf(f, "%d", &buses[k].waiting);
            for (int j = 0; j < buses[k].waiting; j++)
                fscanf(f, "%s", buses[k].line[j]);
        }
        fclose(f);
    }
    else printf("Cannot read the file\n");   // normal the first time
}
void showQueue(struct bus buses[])
{
    for (int k = 0; k < 3; k++)                       // each bus
        for (int j = 0; j < buses[k].waiting; j++)    // each person, first to last
            printf("Bus %d: %s\n", buses[k].bus_no, buses[k].line[j]);
}
void searchQueue(struct bus buses[])
{
    char name[50];
    printf("Name? ");
    scanf("%s", name);

    for (int k = 0; k < 3; k++)                        // each bus
        for (int j = 0; j < buses[k].waiting; j++)     // each person in line
            if (strcmp(buses[k].line[j], name) == 0)   // same word?
            {
                printf("%s is number %d for bus %d\n", name, j + 1, buses[k].bus_no);
                return;
            }
    printf("Not in any line\n");
}
int main()
{
    struct bus buses[3] = {
        {5, "Alexandria", 14},
        {7, "Aswan", 18},
        {9, "Hurghada", 21}
    };
    int choice = -1;
   
    loadData(buses);
  
    while (choice != 0)
    {
        printf("\n0. Exit\n1. Show buses\n2. Book\n3. Find ticket\n4. Cancel\n5. Sort tickets\n6. Waiting line\n7. Search waiting line\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1)
            for (int k = 0; k < 3; k++)
                showSeats(buses[k]);

        if (choice == 2)
            bookTicket(buses);
        if (choice == 3)
            searchTicket();
        if (choice == 4)
            cancelTicket(buses);
        if (choice == 5)
            sortTickets();
        if (choice == 6)
            showQueue(buses);
        if (choice == 7)
            searchQueue(buses);

        saveData(buses);
    }
    return 0;
}