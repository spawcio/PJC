#ifndef UNTITLED6_CREATURES_H
#define UNTITLED6_CREATURES_H

#include "iostream"
#include "vector"
enum Ele{Water,Earth,Wind,Fire,Ice,Steel};
class Creatures {
private:
    std::string const Name;
    int str;
    double dex;
    double hp;
    Ele element;
    std::string const powName;
    int powDmg;
    int uses;
    int exp;
    int expNext;
    bool powType;
    double maxHp;
public:

    Creatures(std::string Name,int str, double dex, double hp, Ele element, std::string powName,int powDmg,int uses,bool powType);

    void evolve();

    double checkEle(Creatures& cr);

    //Getters
    const std::string &getName() const;

    int getStr() const;

    double getDex() const;

    double getHp() const;

    const std::string &getPowName() const;

    int getPowDmg() const;

    bool isPowType() const;//0-offensive, 1- defensive

    int getUses() const;

    int getExp() const;

    int getExpNext() const;

    double getMaxHp() const;

    std::string getElement() const;


    //Setters
    void setHp(double hp);

    void setUses(int uses);

    void setExp(int exp);


};


#endif //UNTITLED6_CREATURES_H
