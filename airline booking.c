#include <stdio.h>
#include <string.h>

#define MAX_FLIGHTS 3
#define MAX_PASSENGERS 50

// Structure to store flight details
struct Flight
{
    int flightNumber;
    char source[30];
    char destination[30];
    float price;
    int totalSeats;
    int availableSeats;
};

// Structure to store passenger details
struct Passenger
{
    int bookingID;
    char name[50];
    int age;
    int flightNumber;
    int booked;
};

// Function declarations
void displayFlights(struct Flight flights[]);
void checkAvailability(struct Flight flights[]);
void bookTicket(struct Flight flights[], struct Passenger passengers[], int *count);
void displayPassengers(struct Passenger passengers[], int count);
void cancelTicket(struct Flight flights[], struct Passenger passengers[], int count);

int main()
{
    struct Flight flights[MAX_FLIGHTS] =
    {
        {101, "Hyderabad", "Delhi", 4500, 50, 50},
        {102, "Hyderabad", "Mumbai", 3500, 40, 40},
        {103, "Hyderabad", "Chennai", 3000, 45, 45}
    };

    struct Passenger passengers[MAX_PASSENGERS];

    int count = 0;
    int choice;

    // Initialize passenger booking status
    for(int i = 0; i < MAX_PASSENGERS; i++)
    {
        passengers[i].booked = 0;
    }

    do
    {
        printf("\n====================================\n");
        printf("   AIRLINE TICKET BOOKING SYSTEM\n");
        printf("====================================\n");

        printf("1. Display Available Flights\n");
        printf("2. Check Seat Availability\n");
        printf("3. Book a Ticket\n");
        printf("4. Display Passenger Records\n");
        printf("5. Cancel a Ticket\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                displayFlights(flights);
                break;

            case 2:
                checkAvailability(flights);
                break;

            case 3:
                bookTicket(flights, passengers, &count);
                break;

            case 4:
                displayPassengers(passengers, count);
                break;

            case 5:
                cancelTicket(flights, passengers, count);
                break;

            case 6:
                printf("Thank you for using our system!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}

// Function to display flight details
void displayFlights(struct Flight flights[])
{
    printf("\nAvailable Flights:\n");

    printf("Flight No.\tSource\t\tDestination\tPrice\tSeats\n");

    for(int i = 0; i < MAX_FLIGHTS; i++)
    {
        printf("%d\t\t%s\t%s\t%.2f\t%d\n",
               flights[i].flightNumber,
               flights[i].source,
               flights[i].destination,
               flights[i].price,
               flights[i].availableSeats);
    }
}

// Function to check seat availability
void checkAvailability(struct Flight flights[])
{
    int number;
    int found = 0;

    printf("Enter Flight Number: ");
    scanf("%d", &number);

    for(int i = 0; i < MAX_FLIGHTS; i++)
    {
        if(flights[i].flightNumber == number)
        {
            printf("\nFlight Number: %d\n", flights[i].flightNumber);
            printf("Source: %s\n", flights[i].source);
            printf("Destination: %s\n", flights[i].destination);
            printf("Available Seats: %d\n", flights[i].availableSeats);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("Flight not found!\n");
    }
}

// Function to book a ticket
void bookTicket(struct Flight flights[],
                struct Passenger passengers[],
                int *count)
{
    int number;
    int found = 0;

    if(*count >= MAX_PASSENGERS)
    {
        printf("Passenger records are full!\n");
        return;
    }

    printf("\nEnter Flight Number: ");
    scanf("%d", &number);

    for(int i = 0; i < MAX_FLIGHTS; i++)
    {
        if(flights[i].flightNumber == number)
        {
            found = 1;

            if(flights[i].availableSeats == 0)
            {
                printf("Sorry! No seats available.\n");
                return;
            }

            passengers[*count].bookingID = 1001 + *count;

            printf("Enter Passenger Name (single name): ");
            scanf("%49s", passengers[*count].name);

            printf("Enter Passenger Age: ");
            scanf("%d", &passengers[*count].age);

            passengers[*count].flightNumber = number;
            passengers[*count].booked = 1;

            flights[i].availableSeats--;

            printf("\nTicket booked successfully!\n");
            printf("Booking ID: %d\n",
                   passengers[*count].bookingID);
            printf("Passenger Name: %s\n",
                   passengers[*count].name);
            printf("Flight Number: %d\n", number);
            printf("Ticket Price: %.2f\n", flights[i].price);
            printf("Remaining Seats: %d\n",
                   flights[i].availableSeats);

            (*count)++;

            break;
        }
    }

    if(found == 0)
    {
        printf("Invalid Flight Number!\n");
    }
}

// Function to display passenger records
void displayPassengers(struct Passenger passengers[], int count)
{
    int found = 0;

    printf("\nPassenger Records:\n");

    printf("Booking ID\tName\tAge\tFlight No.\n");

    for(int i = 0; i < count; i++)
    {
        if(passengers[i].booked == 1)
        {
            printf("%d\t\t%s\t%d\t%d\n",
                   passengers[i].bookingID,
                   passengers[i].name,
                   passengers[i].age,
                   passengers[i].flightNumber);

            found = 1;
        }
    }

    if(found == 0)
    {
        printf("No passenger records available.\n");
    }
}

// Function to cancel a ticket
void cancelTicket(struct Flight flights[],
                  struct Passenger passengers[],
                  int count)
{
    int id;
    int found = 0;

    printf("Enter Booking ID to cancel: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++)
    {
        if(passengers[i].bookingID == id &&
           passengers[i].booked == 1)
        {
            for(int j = 0; j < MAX_FLIGHTS; j++)
            {
                if(flights[j].flightNumber ==
                   passengers[i].flightNumber)
                {
                    flights[j].availableSeats++;
                    break;
                }
            }

            passengers[i].booked = 0;

            printf("Ticket cancelled successfully!\n");

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("Booking ID not found!\n");
    }
}