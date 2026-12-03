#include <iostream>
#include <iomanip>
#include <list>
#include <conio.h>
#include <string>
#include <fstream>
#include "PostOffice.h"
using namespace std;

//class Service
//{
//protected:
//    string type;
//    int price;
//    string description;
//    double weight;
//public:
//    Service():type("no name"),price(0),description("no description"),weight(0){}
//    Service(string n, string d, double w) :type(n), description(d), price(0)
//    {
//        weight = (w > 0) ? w : 0;
//    }
//    void SetWeight(double w)
//    {
//        weight = (w > 0) ? w : 0;
//    }
//    void SetType(string t)
//    {
//        type = t;
//    }
//    void SetDescription(string d)
//    {
//        description = d;
//    }
//    void SetPrice(int p)
//    {
//        price = (p > 0) ? p : 0;
//    }
//    string GetName()const
//    {
//        return type;
//    }
//    virtual void PrintInfo()const = 0;
//    virtual double CalculatePrice() = 0;
//    virtual ~Service() = 0 {};
//
//};
//
//class StandardDelivery:public Service
//{
//public:
//    StandardDelivery():Service()
//    {
//        price = 50;
//    }
//    StandardDelivery(string n, string d, double w):Service(n,d,w)
//    {
//        price = 50;
//    }
//    void PrintInfo()const override
//    {
//        cout << "-------------Standard Delivery-------------" << endl;
//        cout << "Type: " << type << endl;
//        cout << "Price: " << price << " UAH" << endl;
//        cout << "Description: " << description << endl;
//        cout << "Weight: " << weight << endl;
//        cout << endl;
//    }
//    double CalculatePrice()override
//    {
//        return price + weight * 10;
//    }
//};
//
//class ExpressDelivery:public Service
//{
//    int deliveryHours;
//public:
//    ExpressDelivery():Service(),deliveryHours(24)
//    {
//        price = 80;
//    }
//    ExpressDelivery(string n, string d, double w,int h):Service(n,d,w)
//    {
//        if (h > 0 && h <= 24)
//            deliveryHours = h;
//        else
//            deliveryHours = 1;
//        price = 80;
//    }
//    void PrintInfo()const override
//    {
//        cout << "-------------Express Delivery-------------" << endl;
//        cout << "Type: " << type << endl;
//        cout << "Price: " << price << " UAH" << endl;
//        cout << "Description: " << description << endl;
//        cout << "Weight: " << weight << endl;
//        cout << "Delivery hours: " << deliveryHours << endl;
//        cout << endl;
//    }
//    double CalculatePrice()override
//    {
//        if(deliveryHours>=20)
//            return price + weight * 15;
//        else
//            return (price + weight * 15) * 1.5;
//    }
//};
//
//class FragileDelivery:public Service
//{
//    int packagingFee;
//public:
//    FragileDelivery():Service(),packagingFee(0)
//    {
//        price = 100;
//    }
//    FragileDelivery(string n, string d, double w,int pF):Service(n,d,w)
//    {
//        if (pF > 0 && pF <= 200)
//            packagingFee = pF;
//        else
//            packagingFee = 0;
//        price = 100;
//    }
//    void PrintInfo()const override
//    {
//        cout << "-------------Fragile Delivery-------------" << endl;
//        cout << "Type: " << type << endl;
//        cout << "Price: " << price << " UAH" << endl;
//        cout << "Description: " << description << endl;
//        cout << "Weight: " << weight << endl;
//        cout << "Packaging fee: " << packagingFee << " UAH"<<endl;
//        cout << endl;
//    }
//    double CalculatePrice()override
//    {
//        return price + weight * 12 + packagingFee;
//    }
//};
//
//class Order
//{
//    int trackingNumber;
//    string senderName;
//    string receiverName;
//    string description;
//    double weight;
//    Service* service;
//    bool isPaid;
//    bool isDelivered;
//public:
//    Order() :trackingNumber(0), senderName("no sender name"),
//        receiverName("no receiver name"), description("no desc"),
//        weight(0), service(nullptr), isPaid(false), isDelivered(false){ }
//    Order(int t,string s,string r,string d,double w,bool isP,bool isD) :
//        senderName(s),receiverName(r), description(d),weight(0), service(nullptr), isPaid(isP),
//        isDelivered(isD)
//    {
//        trackingNumber = (t > 0) ? t : 0;
//        weight = (w > 0) ? w : 0;
//    }
//    int GetTrackingNumber()const
//    {
//        return trackingNumber;
//    }
//    void MarkAsDelivered()
//    {
//        isDelivered = true;
//    }
//    void AddService(Service* service)
//    {
//        this->service = service;
//        if (this->service != nullptr) {
//            this->service->SetWeight(this->weight);
//        }
//    }
//    void PrintReceipt()const
//    {
//        cout << "-----------Receipt-----------" << endl;
//        cout << char(218) << "--------------------------" << char(191) << endl;
//
//        cout << "| " << left << setw(25) << ("Receipt: " + to_string(trackingNumber)) << "|" << endl;
//        cout << "| " << left << setw(25) << ("Sender: " + senderName) << "|" << endl;
//        cout << "| " << left << setw(25) << ("Receiver: " + receiverName) << "|" << endl;
//        cout << "| " << left << setw(25) << ("Item: " + description) << "|" << endl;
//        cout << "| Weight: " << left << setw(17) << weight << "|" << endl;
//
//        if (service != nullptr)
//        {
//            cout << "| Service: " << left << setw(16) << service->GetName() << "|" << endl;
//            cout << "| To pay: " << setw(12) << (service->CalculatePrice()) << " UAH |" << endl;
//        }
//
//        cout << char(192) << "--------------------------" << char(217) << endl;
//    }
//};
//
//class PostOffice
//{
//    list<Service*> services;
//    list<Order> activeOrders;
//    list<Order> deliveredOrders;
//public:
//    PostOffice()
//    {
//        services.push_back(new StandardDelivery("Standard", "3-5 days across Ukraine", 0));
//        services.push_back(new ExpressDelivery("Express", "Fast delivery within 24h", 0, 12));
//        services.push_back(new FragileDelivery("Fragile", "Bubble wrap & insurance", 0, 50));
//    }
//    
//    void AddService(Service* s)
//    {
//        services.push_back(s);
//    }
//    void CreateNewService()
//    {
//        cout << "Create new service!!!" << endl;
//        cout << "Enter type(1-default,2-express,3-fragile): ";
//        char choice = _getch();
//        cout << choice << endl;
//        string type, description;
//        cout << "Enter type(e.g. Nova Poshta Standard): ";
//        getline(cin, type);
//        cout << "Enter description: ";
//        getline(cin, description);
//        if (choice == '1')
//            services.push_back(new StandardDelivery(type, description, 0));
//        else if (choice == '2')
//        {
//            int hours;
//            cout << "Enter delivery hours(1-24): ";
//            cin >> hours;
//            cin.ignore();
//            services.push_back(new ExpressDelivery(type, description, 0, hours));
//        }
//        else if (choice == '3')
//        {
//            int packagingFee;
//            cout << "Enter packaging fee(UAH): ";
//            cin >> packagingFee;
//            cin.ignore();
//            services.push_back(new FragileDelivery(type, description, 0, packagingFee));
//        }
//        else
//            throw exception("Invalid value");
//    }
//
//    void PrintInfo()const
//    {
//        if (services.empty())
//        {
//            cout << "No services available." << endl;
//            return;
//        }
//        cout << "-----------Services-----------" << endl;
//        for (auto it = services.begin(); it != services.end();it++)
//        {
//            (*it)->PrintInfo();
//        }
//    }
//
//    void EditService()
//    {
//        if (services.empty())
//            return;
//        PrintInfo();
//        int index;
//        cout << "Enter service number to edit: ";
//        cin >> index;
//        cin.ignore();
//        if (index > 0 && index <= services.size())
//        {
//            auto it = services.begin();
//            for (int i = 0; i < index - 1; i++)
//            {
//                it++;
//            }
//            string newType, newDesc;
//            int newPrice;
//
//            cout << "Enter new name: ";
//            getline(cin, newType);
//            cout << "Enter new description: ";
//            getline(cin, newDesc);
//            cout << "Enter new base price (UAH): ";
//            cin >> newPrice;
//            cin.ignore();
//            (*it)->SetType(newType);
//            (*it)->SetDescription(newDesc);
//            (*it)->SetPrice(newPrice);
//        }
//        else
//            throw exception("Invalid index");
//    }
//
//    void DeleteService()
//    {
//        if (services.empty())
//            return;
//        PrintInfo();
//        int index;
//        cout << "Enter service number to delete: ";
//        cin >> index;
//        cin.ignore();
//        if (index > 0 && index <= services.size())
//        {
//            auto it = services.begin();
//            for (int i = 0; i < index - 1; i++)
//            {
//                it++;      
//            }
//            delete* it;
//            services.erase(it);
//        }
//        else
//            throw exception("Invalid index");
//    }
//
//    void CreateOrder()
//    {
//        if (services.empty())
//            return;
//        PrintInfo();
//        cout << "Enter service number to choose: " << endl;
//        char item = _getch();
//        int index = item - '0';
//        if (index > 0 && index <= services.size())
//        {
//            auto it = services.begin();
//            for (int i = 0; i < index - 1; i++)
//            {
//                it++;
//            }
//            string senderName, receiverName, description;
//            double weight;
//            bool isPaid;
//            int trackingNumber;
//            cout << "Enter tracking number: ";
//            cin >> trackingNumber;
//            cin.ignore();
//            cout << "Enter sender name: ";
//            getline(cin, senderName);
//            cout << "Enter receiver name: ";
//            getline(cin, receiverName);
//            cout << "Enter description: ";
//            getline(cin, description);
//            cout << "Enter weight: ";
//            cin >> weight;
//            cin.ignore();
//            cout << "Is paid? (1 - yes, 0 - no): ";
//            char paidChoice = _getch();
//            cout << paidChoice << endl;
//            if (paidChoice == '1')
//                isPaid = true;
//            else
//                isPaid = false;
//            Order newOrder(trackingNumber, senderName, receiverName, description, weight, isPaid, false);
//            newOrder.AddService(*it);
//            newOrder.PrintReceipt();
//            activeOrders.push_back(newOrder);
//        }
//        else
//            throw exception("Invalid index");
//    }
//
//    void DeliverOrder()
//    {
//        if (activeOrders.empty())
//            return;
//        int number;
//        cout << "Enter tracking number: ";
//        cin >> number;
//        cin.ignore();
//        for (auto it = activeOrders.begin(); it != activeOrders.end();it++)
//        {
//            if (it->GetTrackingNumber() == number)
//            {
//                it->MarkAsDelivered();
//                deliveredOrders.push_back(*it);
//                activeOrders.erase(it);
//                cout << "Package successfully delivered" << endl;
//                return;
//            }       
//        }
//        throw exception("Invalid tracking number");
//
//    }
//
//    void ShowActiveOrders()const
//    {
//        if (activeOrders.empty())
//        {
//            cout << "No active orders." << endl;
//            return;
//        }
//        cout << "-----------Active orders-----------" << endl;
//        for (auto it = activeOrders.begin(); it != activeOrders.end();it++)
//        {
//            it->PrintReceipt();
//        }
//    }
//    void ShowDeliveredOrders()const
//    {
//        if (deliveredOrders.empty())
//        {
//            cout << "No delivered orders." << endl;
//            return;
//        }
//        cout << "-----------Delivered orders-----------" << endl;
//        for (auto it = deliveredOrders.begin(); it != deliveredOrders.end();it++)
//        {
//            it->PrintReceipt();
//        }
//    }
//
//    ~PostOffice()
//    {
//        for (Service* s : services)
//        {
//            delete s;
//        }
//        activeOrders.clear();
//        deliveredOrders.clear();
//    }
//};

int main()
{
    
    Order order1("TTN-325252", "Oleksiy", "Maksym", "Gaming Mouse", 1.5, true, false);
    order1.PrintReceipt();
    PostOffice p1;
    p1.PrintInfo();
    char choice;
    do
    {
        system("cls");
        cout << "-------------------- Menu ----------------------" << endl;       
        cout << "Create new service                           [1]" << endl;
        cout << "Print all services                           [2]" << endl;
        cout << "Edit service                                 [3]" << endl;
        cout << "Delete service                               [4]" << endl;
        cout << "Create order                                 [5]" << endl;
        cout << "Deliver order                                [6]" << endl;
        cout << "Show active orders                           [7]" << endl;
        cout << "Show delivered orders                        [8]" << endl;
        cout << "Exit                                         [0]" << endl;
        choice = _getch();
        system("cls");
        try
        {
            switch (choice)
            {
            case '0':
                cout << "Have a nice day" << endl;
                break;
            case '1':
                p1.CreateNewService();
                break;
            case '2':
                p1.PrintInfo();
                break;
            case '3':
                p1.EditService();
                break;
            case '4':
                p1.DeleteService();
                break;
            case '5':
                p1.CreateOrder();
                break;
            case '6':
                p1.DeliverOrder();
                break;
            case '7':
                p1.ShowActiveOrders();
                break;
            case '8':
                p1.ShowDeliveredOrders();
                break;
            default:
                cout << "Error choice" << endl;
                break;
            }       
        }
        catch (exception ex)
        {
            cout << ex.what() << endl;
        }
        catch (...)
        {
            cout << "Some error" << endl;
        }
        if (choice != '0')
        {
            cout << "Press any key......";
            _getch();
        }


    } while (choice != '0');
}

