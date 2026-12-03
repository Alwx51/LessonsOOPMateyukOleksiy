#pragma once
#include "Service.h"

class Order
{
    string trackingNumber;
    string senderName;
    string receiverName;
    string description;
    double weight;
    Service* service;
    bool isPaid;
    bool isDelivered;
public:
    Order() :trackingNumber("no number"), senderName("no sender name"),
        receiverName("no receiver name"), description("no desc"),
        weight(0), service(nullptr), isPaid(false), isDelivered(false) {}
    Order(string t, string s, string r, string d, double w, bool isP, bool isD) :
        trackingNumber(t), senderName(s), receiverName(r), description(d), weight(0),
        service(nullptr), isPaid(isP), isDelivered(isD)
    {
        weight = (w > 0) ? w : 0;
    }
    string GetTrackingNumber()const{ return trackingNumber; }
    string GetSenderName()const{ return senderName; }
    string GetReceiverName()const{ return receiverName; }
    string GetDescription()const{ return description; }
    double GetWeight()const{ return weight; }
    Service* GetService() const { return service; }
    bool GetIsPaid() const { return isPaid; }
    bool GetIsDelivered() const { return isDelivered; }
    void MarkAsDelivered(){ isDelivered = true; }
    void AddService(Service* service);
    void PrintReceipt()const;
};