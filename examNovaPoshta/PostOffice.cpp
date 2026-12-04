#include "PostOffice.h"
#include <iostream>
#include <conio.h>
#include <string>
using namespace std;

PostOffice::PostOffice()
{
    services.push_back(new StandardDelivery("Standard", "3-5 days across Ukraine", 0));
    services.push_back(new ExpressDelivery("Express", "Fast delivery within 24h", 0, 12));
    services.push_back(new FragileDelivery("Fragile", "Bubble wrap & insurance", 0, 50));

    ReadActiveOrders();
    ReadDeliveredOrders();
}


void PostOffice::CreateNewService()
{
    cout << "Create new service!!!" << endl;
    cout << "Enter type(1-default,2-express,3-fragile): ";
    char choice = _getch();
    cout << choice << endl;
    string type, description;
    cout << "Enter type(e.g. Nova Poshta Standard): ";
    getline(cin, type);
    cout << "Enter description: ";
    getline(cin, description);
    if (choice == '1')
        services.push_back(new StandardDelivery(type, description, 0));
    else if (choice == '2')
    {
        int hours;
        cout << "Enter delivery hours(1-24): ";
        cin >> hours;
        cin.ignore();
        services.push_back(new ExpressDelivery(type, description, 0, hours));
    }
    else if (choice == '3')
    {
        int packagingFee;
        cout << "Enter packaging fee(UAH): ";
        cin >> packagingFee;
        cin.ignore();
        services.push_back(new FragileDelivery(type, description, 0, packagingFee));
    }
    else
        throw exception("Invalid value");
}

void PostOffice::PrintInfo() const
{
    if (services.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    int count = 0;
    cout << "------------------Services-----------------" << endl;
    for (auto it = services.begin(); it != services.end();it++)
    {
        (*it)->PrintInfo();
        count++;
    }
    cout << "Count of services: " << count << endl;
}

void PostOffice::EditService()
{
    if (services.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    PrintInfo();
    cout << "Enter service number to edit: "<<endl;
	char item = _getch();
	cout << item << endl;   
    int index = item - '0';
    if (index > 0 && index <= services.size())
    {
        auto it = services.begin();
        for (int i = 0; i < index - 1; i++)
        {
            it++;
        }
        string newType, newDesc;
        int newPrice;
        cout << "Enter new type(Standart,Express,Fragile): ";
        getline(cin, newType);
        if(newType == "Standart" || newType == "Express" || newType == "Fragile")
		    throw exception("Invalid type");
      
        cout << "Enter new description: ";
        getline(cin, newDesc);
        cout << "Enter new price (UAH): ";
        cin >> newPrice;
        cin.ignore();
        (*it)->SetType(newType);
        (*it)->SetDescription(newDesc);
        (*it)->SetPrice(newPrice);
    }
    else
        throw exception("Invalid index");
}

void PostOffice::DeleteService()
{
    if (services.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    PrintInfo();
    
    cout << "Enter service number to delete: ";
    char item = _getch();
    cout << item << endl;
    int index = item - '0';
    if (index > 0 && index <= services.size())
    {
        auto it = services.begin();
        for (int i = 0; i < index - 1; i++)
        {
            it++;
        }
        delete* it;
        services.erase(it);
    }
    else
        throw exception("Invalid index");
}

void PostOffice::CreateOrder()
{
    if (services.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    PrintInfo();
    cout << "Enter service number to choose: " << endl;
    char item = _getch();
    cout << item << endl;
    int index = item - '0';
    if (index > 0 && index <= services.size())
    {
        auto it = services.begin();
        for (int i = 0; i < index - 1; i++)
        {
            it++;
        }
        string trackingNumber,senderName, receiverName;
        double weight;
        bool isPaid;
        cout << "Enter tracking number: ";
        getline(cin, trackingNumber);
        cout << "Enter sender name: ";
        getline(cin, senderName);
        cout << "Enter receiver name: ";
        getline(cin, receiverName);
        cout << "Enter weight(kg): ";
        cin >> weight;
        cin.ignore();
        cout << "Is paid? (1 - yes, 0 - no): ";
        char paidChoice = _getch();
        cout << paidChoice << endl;
        if (paidChoice == '1')
            isPaid = true;
        else if(paidChoice == '0')
            isPaid = false;
        else
            throw exception("Invalid choice");
        Order newOrder(trackingNumber, senderName, receiverName, (*it)->GetDescription(), weight, isPaid, false);
        newOrder.AddService(*it);
        newOrder.PrintReceipt();
        activeOrders.push_back(newOrder);
    }
    else
        throw exception("Invalid index");
}

void PostOffice::DeliverOrder()
{
    if (activeOrders.empty())
    {
        cout << "Services empty" << endl;
        return;
    }  
    ShowActiveOrders();
    string number;
    cout << "Enter tracking number: ";
    getline(cin, number);
    for (auto it = activeOrders.begin(); it != activeOrders.end();it++)
    {
        if (it->GetTrackingNumber() == number)
        {
            it->MarkAsDelivered();
            deliveredOrders.push_back(*it);
            activeOrders.erase(it);
            cout << "Package successfully delivered" << endl;
            return;
        }
    }
    throw exception("Invalid tracking number");

}

void PostOffice::ShowActiveOrders() const
{
    if (activeOrders.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    cout << "------------------Active orders-----------------" << endl;
    for (auto it = activeOrders.begin(); it != activeOrders.end();it++)
    {
        it->PrintReceipt();
    }
}

void PostOffice::ShowDeliveredOrders() const
{
    if (deliveredOrders.empty())
    {
        cout << "Services empty" << endl;
        return;
    }
    cout << "----------------Delivered orders----------------" << endl;
    for (auto it = deliveredOrders.begin(); it != deliveredOrders.end();it++)
    {
        it->PrintReceipt();
    }
}

void PostOffice::SaveActiveOrders()const
{
    ofstream outActive("active.txt");
    for (auto it = activeOrders.begin();it != activeOrders.end();it++)
    {
        string srvName = (it->GetService() != nullptr) ? it->GetService()->GetName() : "None";
        outActive << it->GetTrackingNumber() << "|"
            << it->GetSenderName() << "|"
            << it->GetReceiverName() << "|"
            << it->GetDescription() << "|"
            << it->GetWeight() << "|"
            << srvName << "|"
            << it->GetIsPaid() << "|"
            << it->GetIsDelivered() << endl;
    }
    outActive.close();
}
void PostOffice::SaveDeliveredOrders()const
{
    ofstream outDelivered("delivered.txt");
    for (auto it = deliveredOrders.begin();it != deliveredOrders.end();it++)
    {
        string srvName = (it->GetService() != nullptr) ? it->GetService()->GetName() : "None";
        outDelivered << it->GetTrackingNumber() << "|"
            << srvName << "|"
            << it->GetReceiverName() << "|"
            << it->GetDescription() << "|"
            << it->GetWeight() << "|"
            << it->GetSenderName() << "|"
            << it->GetIsPaid() << "|"
            << it->GetIsDelivered() << endl;
    }
    outDelivered.close();
}

void PostOffice::ReadActiveOrders()
{
    ifstream inActive("active.txt");
    if (!inActive.is_open()) return;
    
    string ttn, sender, receiver, desc, weightStr, srvName, paidStr, delivStr;
    if (!getline(inActive, ttn, '|')) return;
    getline(inActive, sender, '|');
    getline(inActive, receiver, '|');
    getline(inActive, desc, '|');
    getline(inActive, weightStr, '|');
    getline(inActive, srvName, '|');
    getline(inActive, paidStr, '|');
    getline(inActive, delivStr);
    Order temp(ttn, sender, receiver, desc, stod(weightStr), stoi(paidStr), stoi(delivStr));
    for (Service* s : services)
    {
        if (s->GetName() == srvName)
        {
            temp.AddService(s);
            break;
        }
    }
    activeOrders.push_back(temp);
    inActive.close();
}

void PostOffice::ReadDeliveredOrders()
{
    ifstream inDelivered("delivered.txt");
    if (!inDelivered.is_open()) return;
    string ttn, sender, receiver, desc, weightStr, srvName, paidStr, delivStr;
    if (!getline(inDelivered, ttn, '|')) return;
    getline(inDelivered, sender, '|');
    getline(inDelivered, receiver, '|');
    getline(inDelivered, desc, '|');
    getline(inDelivered, weightStr, '|');
    getline(inDelivered, srvName, '|');
    getline(inDelivered, paidStr, '|');
    getline(inDelivered, delivStr);
    Order temp(ttn, sender, receiver, desc, stod(weightStr), stoi(paidStr), stoi(delivStr));
    for (Service* s : services)
    {
        if (s->GetName() == srvName)
        {
            temp.AddService(s);
            break;
        }
    }
    deliveredOrders.push_back(temp);
    inDelivered.close();
}

PostOffice::~PostOffice()
{
    SaveActiveOrders();
    SaveDeliveredOrders();
    for (Service* s : services)
    {
        delete s;
    }
    activeOrders.clear();
    deliveredOrders.clear();
}
