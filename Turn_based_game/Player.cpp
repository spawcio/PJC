#include "Player.h"

void Player::add(Creatures &cr) {
    v.push_back(cr);
}

/**
 *
 * @param cr
 * @param d
 * @param elestr
 *
 * Metoda wykonuje akcje wybrana przez gracza
 */
void Player::action(Creatures &cr,int posit,double elestr,int act) {
    switch (act) {
        case 1:
            if(rand()%101<=cr.getDex()){
                std::cout<<Player::v.at(posit).getName()<<" missed\n";
            }else{
                cr.setHp(cr.getHp()-(Player::v.at(posit).getStr()*elestr));
                std::cout<<Player::v.at(posit).getName()<<" has dealt "<<Player::v.at(posit).getStr()*elestr<<" damage!\n";
            }
            setHasMoved(true);
            break;
        case 2:

            if(Player::v.at(posit).getUses()!=0) {
                if(!Player::v.at(posit).isPowType()) {
                    if (rand() % 101 <= cr.getDex()) {
                        std::cout << Player::v.at(posit).getName() << " missed\n";
                        Player::v.at(posit).setUses(Player::v.at(posit).getUses() - 1);
                    } else {
                        cr.setHp(cr.getHp() - (Player::v.at(posit).getPowDmg() * elestr));
                        std::cout << Player::v.at(posit).getName() << " uses " << Player::v.at(posit).getPowName()
                                  << " which deals " << Player::v.at(posit).getPowDmg() * elestr
                                  << " damage!\n";
                        Player::v.at(posit).setUses(Player::v.at(posit).getUses() - 1);
                    }
                }else{
                    if(Player::v.at(pos).getHp()+Player::v.at(posit).getPowDmg()<=Player::v.at(posit).getMaxHp()) {
                        Player::v.at(posit).setHp(Player::v.at(posit).getHp() + Player::v.at(posit).getPowDmg());

                    }
                    else
                        Player::v.at(posit).setHp(Player::v.at(posit).getMaxHp());

                    std::cout<<Player::v.at(posit).getName()<<" heals for "<<Player::v.at(posit).getPowDmg()<<" health";
                    Player::v.at(posit).setUses(Player::v.at(posit).getUses() - 1);
                }
                setHasMoved(true);
            }else {
                std::cout << "You dont have any more uses!\n";
                setHasMoved(false);
            }
            break;
        case 3:
            std::cout<<"Choose creature:\n";
            int p;
            for (int i = 0; i < v.size(); ++i) {
                if(Player::v.at(i).getHp()<=0)
                    std::cout<<i+1<<"."<<Player::v.at(i).getName()<<" !DEAD!\n";
                else
                    std::cout<<i+1<<"."<<Player::v.at(i).getName()<<"\n";
            }
            std::cout<<v.size()+1<<".Return\n";
            std::cin >> p;
            if(p<v.size()) {
                if (Player::v.at(p).getHp() <= 0) {
                    std::cout << "You have to choose a creature that is alive!\n";
                } else
                    setPos(p - 1);
                setHasMoved(true);
            }else {
                if(p!=v.size()+1)
                std::cout<<"Choose a number that is on the screen\n";
                setHasMoved(false);
            }
            break;
        case 4:
            if(Player::v.at(posit).getExp()>=Player::v.at(posit).getExpNext()) {
                Player::v.at(posit).evolve();
                setHasMoved(true);
            }else {
                Player::v.at(posit).evolve();
                setHasMoved(false);
            }
            break;
        default:
            std::cout<<"Invalid action\n";
            setHasMoved(false);
            break;
    }
}

int Player::getPos() const {
    return pos;
}

void Player::setPos(int position) {
    Player::pos = position;
}

void Player::setHasMoved(bool Moved) {
    Player::hasMoved = Moved;
}

bool Player::isHasMoved() const {
    return hasMoved;
}
