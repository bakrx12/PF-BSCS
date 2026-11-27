/* PROBLEM (quest 2):
    City needs car tracking system
    for smog-free city-registered cars
    total number of cars are UNKNOWN
    lahore registered plates in entries.txt

using prototypes function:
    // bool isValid(char plates[])
    // int parkingFee(int hours)
    if car plate starts with LE, or LH: valid
    if >1h then *100
    if <1h then *200 per every hour

Task:
    read file in main()
    call isValid(plate)
        if true then count++
        count for allowed cars
        for rejection just subtract
        by total no. of cars read
    call parkingFee to calculate fee

Sample Output:
    Allowed: x
    Rejected: x
    Parking Fee: x
*/

#include<iostream>
#include<fstream>
using namespace std;

bool isValid(char plates[]);
int parkingFee(int hours);

int main()
{
    ifstream read("entries.txt");
    if(!read)
    {
        cout << "Error! File couldn't be opened!";
        return 1;
    }

    const int plateLen = 10;
    char plate[plateLen];
    int hours = 0;
    int readCars = 0;
    int allowedCars = 0;
    int rejectedCars = 0;
    int revenue = 0;

    while(/*[MISTAKE: readCars < [plateLen]] &&*/ read.getline(plate, plateLen, ' '))
    {
        read >> hours;
        read.ignore();
        readCars++;

        if (isValid(plate))
        {
            allowedCars++;
            revenue += parkingFee(hours);
        }

    }
    read.close();

    rejectedCars = readCars - allowedCars;
    cout << "Allowed: " << allowedCars;
    cout << "\nRejected: " << rejectedCars;
    cout << "\nParking Fee: " << revenue;

}

bool isValid(char plates[]) 
{
    if(plates[0] == 'L' && (plates[1] == 'E' || plates[1] == 'H'))
    {
        return true;
    }
    else
    {
        return false;
    }
}

int parkingFee(int hours)
{
    if (hours < 1)
    {
        return hours*100;
    }
    else if (hours >= 1)
    {
        return hours*200;
    }
}