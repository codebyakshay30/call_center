#include <iostream>
#include "CallCenter.cpp"

using namespace std;

int main()
{
    cout << "\n  Loading previous records...\n";
    loadFromFile();

    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        if (choice == 1)      addCustomer();
        else if (choice == 2) serveCustomer();
        else if (choice == 3) viewNextCustomer();
        else if (choice == 4) displayQueue();
        else if (choice == 5) totalWaitingCalls();
        else if (choice == 6) viewCompletedCalls();
        else if (choice == 7) searchCustomer();
        else if (choice == 8) issueStatistics();
        else if (choice == 9) generateReport();
        else if (choice == 0) cout << "\n  Thank you. Goodbye!\n\n";
        else                  cout << "\n  Invalid choice. Try again.\n";

    } while (choice != 0);

    return 0;
}