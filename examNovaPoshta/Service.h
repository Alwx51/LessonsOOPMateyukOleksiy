#pragma once
#include <iostream>
using namespace std;

class Service
{
protected:
    string type;
    int price;
    string description;
    double weight;
public:
    Service():type("no name"), price(0), description("no description"), weight(0) {};
    Service(string n, string d, double w) : type(n), description(d), price(0)
    {
        weight = (w > 0) ? w : 0;
    }
    void SetWeight(double w) { weight = (w > 0) ? w : 0; }
    void SetType(string t){ type = t; }
    void SetDescription(string d){ description = d; }
    void SetPrice(int p){ price = (p > 0) ? p : 0; }
    string GetName()const{ return type; }
    string GetDescription()const { return description; }
    virtual void PrintInfo()const = 0;
    virtual double CalculatePrice() = 0;
    virtual ~Service() = 0 {};

};

class StandardDelivery :public Service
{
public:
    StandardDelivery() :Service()
    {
        price = 50;
    }
    StandardDelivery(string n, string d, double w) : Service(n, d, w)
    {
        price = 50;
    }
    void PrintInfo()const override;
    double CalculatePrice()override
    {
        return price + weight * 10;
    }
};

class ExpressDelivery :public Service
{
    int deliveryHours;
public:
    ExpressDelivery() :Service(), deliveryHours(24)
    {
        price = 80;
    }
    ExpressDelivery(string n, string d, double w, int h);
    void PrintInfo()const override;
    double CalculatePrice()override;
};

class FragileDelivery :public Service
{
    int packagingFee;
public:
    FragileDelivery() :Service(), packagingFee(0)
    {
        price = 100;
    }
    FragileDelivery(string n, string d, double w, int pF);
    void PrintInfo()const override;
    double CalculatePrice()override
    {
        return price + weight * 12 + packagingFee;
    }
};