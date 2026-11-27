/* PROBLEM STATEMENT:
A training centre records who attended a workshop in attendance.txt
Ln 1 holds the date as dd-mm-yyy. Every ln after it holds Full Name, Minutes
A name may contains spaces (At most 29 characters) but never a comma
There are at most 40 attendees; the exact number is not known

TASK:
Using only fstream, iostream, and cstrin, write C++ Program that:
1.   displays Workshop on d/m/yyyy (04-11-2026 is shown as 4/11/2026)
2.   displays each attendee as Full Name: M min
3.   Write every attendee >45 minute to certificates.txt
     (one name per line, created fresh every run)
4.   Display summary lines below, the total attendees,
     the average minutes, certificate issued,
     and attendee with maximum attendance
5.   Display error message if not file/attendee not found */

#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

int main()
{
    const int maxAttendees = 40;
    const int maxName = 30; 

    int dd, mm, yyyy;
    char sep;
    char name[maxAttendees][maxName];
    int min[maxAttendees];
    int totalAttendees = 0;
    double averageMinutes = 0;
    int issueCertificate = 0;
    int sum = 0;

    int unemployedID = 0;

    ifstream readAttendees("attendance.txt");
    ofstream writeCertificate("certificates.txt");

    if (!readAttendees)
    {
        cout << "No attendance.txt found \n";
        return 1;
    }

    readAttendees >> dd >> sep >> mm >> sep >> yyyy;
    sep = '/';
    
    cout << "Workshop on " << dd << sep << mm << sep << yyyy <<endl;

    readAttendees.ignore(100, '\n');
        int i = 0;

    while(!readAttendees.eof() && i < maxAttendees)
    {
        readAttendees.getline(name[i], maxName, ',');
        readAttendees >> min[i];

        if(readAttendees.fail())
        {
            break;
        }
        
        readAttendees.ignore(100, '\n');

        

        totalAttendees++;
        sum += min[i];
        averageMinutes = (sum)*1.0/totalAttendees;

        cout << name[i] << ": " << min[i] << " min" << endl;

        if (min[i] >= 45)
        {
            writeCertificate << name[i] << "\n";
            issueCertificate++;
        }

        if(min[unemployedID] < min[i])
        {
            unemployedID = i;
        }

        i++;
    }

    readAttendees.close();

    if(totalAttendees == 0)
    {
        cout << "No attendees found";
    }
    else
    {
        cout << endl;
        cout << "Total Attendees: " << totalAttendees << endl;
        cout << "Average Minutes: " << averageMinutes << endl;
        cout << "Certificate Issued: " << issueCertificate << endl;
        cout << "Unemployed: " << name[unemployedID] << " " << min[unemployedID] << endl;
    }

    writeCertificate.close();

    return 0;
}