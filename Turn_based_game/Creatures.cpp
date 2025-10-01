#include "Creatures.h"
#include <utility>


Creatures::Creatures(std::string Name,int str, double dex, double hp,Ele element, std::string powName, int powDmg, int uses,bool powType) : Name(std::move(Name)), str(str),
                                                                                                      dex(dex), hp(hp),element(element),powName(std::move(powName)),powDmg(powDmg),uses(uses),exp(0), expNext(50),maxHp(hp),powType(powType) {}
/**
 * Metoda pozwala na ewolucje stworzenia
 */
void Creatures::evolve() {
    if(exp>=expNext){
        int choice;
        std::cout<<getName()<<" evolves. You have two attribute points. Choose attributes to upgrade: \n";
        std::cout<<"1.Sila\n";
        std::cout<<"2.Zrecznosc\n";
        std::cout<<"3.Punkty Zycia\n";
        for (int i = 0; i < 2; ++i) {
            std::cin >> choice;
            switch (choice) {
                case 1:
                    str++;
                    break;
                case 2:
                    dex++;
                    break;
                case 3:
                    hp++;
                    maxHp++;
                    break;
                default:
                    break;
            }
        }
        expNext=expNext+50;
        exp=0;
    }else{
        std::cout<<"You do not have enough EXP!\n";
    }
}

const std::string &Creatures::getName() const {
    return Name;
}

int Creatures::getStr() const {
    return str;
}

double Creatures::getDex() const {
    return dex;
}

double Creatures::getHp() const {
    return hp;
}

const std::string &Creatures::getPowName() const {
    return powName;
}

int Creatures::getPowDmg() const {
    return powDmg;
}

int Creatures::getUses() const {
    return uses;
}

int Creatures::getExp() const {
    return exp;
}

int Creatures::getExpNext() const {
    return expNext;
}

/**
 *
 * @param cr
 * @return mnoznik obrazen
 * Metoda sprawdza czy zywiol stworzenia jest silny lub slaby przeciwko zywiolowi stworzenia przeciwnika
 */
double Creatures::checkEle(Creatures &cr) {
    switch (element) {
        case Water:
            switch (cr.element) {
                case Water:
                    return 0.8;
                case Earth:
                    return 1.2;
                case Wind:
                    return 1;
                case Fire:
                    return 1.2;
                case Ice:
                    return 1;
                case Steel:
                    return 1;
                default:
                    break;
            }
            break;
        case Earth:
            switch (cr.element) {
                case Water:
                    return 1;
                case Earth:
                    return 1;
                case Wind:
                    return 0.8;
                case Fire:
                    return 1.2;
                case Ice:
                    return 1.2;
                case Steel:
                    return 1.2;
                default:
                    break;
            }
            break;
        case Wind:
            switch (cr.element) {
                case Water:
                    return 1;
                case Earth:
                    return 0.8;
                case Wind:
                    return 1;
                case Fire:
                    return 1;
                case Ice:
                    return 1.2;
                case Steel:
                    return 0.8;
                default:
                    break;
            }
            break;
        case Fire:
            switch (cr.element) {
                case Water:
                    return 0.8;
                case Earth:
                    return 0.8;
                case Wind:
                    return 1;
                case Fire:
                    return 1;
                case Ice:
                    return 1.2;
                case Steel:
                    return 1.2;
                default:
                    break;
            }
            break;
        case Ice:
            switch (cr.element) {
                case Water:
                    return 0.8;
                case Earth:
                    return 1.2;
                case Wind:
                    return 1;
                case Fire:
                    return 0.8;
                case Ice:
                    return 0.8;
                case Steel:
                    return 1;
                default:
                    break;
            }
            break;
        case Steel:
            switch (cr.element) {
                case Water:
                    return 1.2;
                case Earth:
                    return 1;
                case Wind:
                    return 1.2;
                case Fire:
                    return 0.8;
                case Ice:
                    return 1;
                case Steel:
                    return 0.8;
                default:
                    break;
            }
            break;
        default:
            break;
    }
}



void Creatures::setHp(double hp1) {
    Creatures::hp = hp1;
}

void Creatures::setUses(int uses1) {
    Creatures::uses = uses1;
}

void Creatures::setExp(int experience) {
    Creatures::exp = experience;
}


double Creatures::getMaxHp() const {
    return maxHp;
}

bool Creatures::isPowType() const {
    return powType;
}

std::string Creatures::getElement() const {
    switch (element) {
        case 0:
            return "Water";
            break;
        case 1:
            return "Earth";
            break;
        case 2:
            return "Wind";
            break;
        case 3:
            return "Fire";
            break;
        case 4:
            return "Ice";
            break;
        case 5:
            return "Steel";
            break;
        default:
            return "???";
            break;
    }

}







