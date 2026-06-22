#ifndef CUSTOMER_CPP
#define CUSTOMER_CPP

#include <string>
using namespace std;

struct Customer
{
    int customerID;
    string customerName;
    string phoneNumber;
    string issueType;
    string priority;
    string status;
    int attempts;
    string arrivalTime;
    string resolvedTime;
    string agentName;
};

#endif