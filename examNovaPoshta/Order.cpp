#include "Order.h"
#include <iomanip>
#include <string>
using namespace std;

void Order::AddService(Service* service)
{
    this->service = service;
    if (this->service != nullptr) {
        this->service->SetWeight(this->weight);
    }
}

void Order::PrintReceipt() const
{
    cout << "--------------------Receipt---------------------" << endl;
    cout << char(218) << "----------------------------------------------" << char(191) << endl;

    cout << "| " << left << setw(45) << ("Receipt: " + trackingNumber) << "|" << endl;
    cout << "| " << left << setw(45) << ("Sender: " + senderName) << "|" << endl;
    cout << "| " << left << setw(45) << ("Receiver: " + receiverName) << "|" << endl;
    cout << "| " << left << setw(45) << ("Description: " + description) << "|" << endl;
    cout << "| Weight: " << left << setw(37) << weight << "|" << endl;

    if (service != nullptr)
    {
        cout << "| Service: " << left << setw(36) << service->GetName() << "|" << endl;
        cout << "| To pay: " << setw(32) << (service->CalculatePrice()) << " UAH |" << endl;
    }

    cout << char(192) << "----------------------------------------------" << char(217) << endl;
}
