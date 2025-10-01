
#ifndef UNTITLED6_PLAYER_H
#define UNTITLED6_PLAYER_H

#include "Creatures.h"
class Player {
int pos=0;
bool hasMoved;
public:
    std::vector<Creatures> v;
    void add(Creatures& cr);
    void action(Creatures& cr,int d,double elestr,int o);

    int getPos() const;

    void setPos(int pos);

    bool isHasMoved() const;

    void setHasMoved(bool hasMoved);
};


#endif //UNTITLED6_PLAYER_H
