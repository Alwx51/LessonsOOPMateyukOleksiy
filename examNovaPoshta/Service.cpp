#include "Service.h"
using namespace std;

void StandardDelivery::PrintInfo() const
{
    cout << "-------------Standard Delivery-------------" << endl;
    cout << "Type: " << type << endl;
    cout << "Price: " << price << " UAH" << endl;
    cout << "Description: " << description << endl;
    cout << "Weight: " << weight << endl;
    cout << endl;
}


ExpressDelivery::ExpressDelivery(string n, string d, double w, int h) : Service(n, d, w)
{
    if (h > 0 && h <= 24)
        deliveryHours = h;
    else
        deliveryHours = 1;
    price = 80;
}

void ExpressDelivery::PrintInfo() const
{
    cout << "-------------Express Delivery-------------" << endl;
    cout << "Type: " << type << endl;
    cout << "Price: " << price << " UAH" << endl;
    cout << "Description: " << description << endl;
    cout << "Weight: " << weight << endl;
    cout << "Delivery hours: " << deliveryHours << endl;
    cout << endl;
}

double ExpressDelivery::CalculatePrice()
{
    if (deliveryHours >= 20)
        return price + weight * 15;
    else
        return (price + weight * 15) * 1.5;
}


FragileDelivery::FragileDelivery(string n, string d, double w, int pF) : Service(n, d, w)
{
    if (pF > 0 && pF <= 200)
        packagingFee = pF;
    else
        packagingFee = 0;
    price = 100;
}

void FragileDelivery::PrintInfo() const
{
    cout << "-------------Fragile Delivery-------------" << endl;
    cout << "Type: " << type << endl;
    cout << "Price: " << price << " UAH" << endl;
    cout << "Description: " << description << endl;
    cout << "Weight: " << weight << endl;
    cout << "Packaging fee: " << packagingFee << " UAH" << endl;
    cout << endl;
}
