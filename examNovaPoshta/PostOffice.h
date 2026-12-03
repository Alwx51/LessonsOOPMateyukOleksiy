#pragma once
#include "Order.h"
#include <list>
#include <string>
#include <conio.h>
#include <fstream>
using namespace std;

class PostOffice
{
    list<Service*> services;
    list<Order> activeOrders;
    list<Order> deliveredOrders;
public:
    PostOffice();

    void AddService(Service* s){ services.push_back(s); }
    void CreateNewService();

    void PrintInfo()const;

    void EditService();

    void DeleteService();

    void CreateOrder();

    void DeliverOrder();

    void ShowActiveOrders()const;
    void ShowDeliveredOrders()const;
    
    void SaveActiveOrders()const;
    void SaveDeliveredOrders()const;
    void ReadActiveOrders();
    void ReadDeliveredOrders();
    void Load();

    ~PostOffice();
};
