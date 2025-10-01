#include "Game.h"
#include "Creatures.h"
#include "fstream"
Game::Game() = default;


void Game::diffChoice() {
    int choice;
    std::cout<<"Choose Difficulty:\n\n";
    std::cout<<"1.Easy\n";
    std::cout<<"2.Medium\n";
    std::cout<<"3.Hard\n";
diff:
    std::cin>>choice;
    switch (choice) {
        case 1:
            enemyDiff=4;
            break;
        case 2:
            enemyDiff=5;
            break;
        case 3:
            enemyDiff=6;
            break;
        default:
            std::cout<<"This difficulty does not exist!\n";
            goto diff;
            break;
    }

}

int Game::getEnemyDiff() const {
    return enemyDiff;
}

/**
 * Metoda laduje stworzenia do wektora
 */
void Game::initialize() {
    creatures.emplace_back("Jeddity",4,4,20,Water,"Water Shuriken",6,3,0);
    creatures.emplace_back("Treytron",2,9,17,Wind,"Tornado",9,1,0);
    creatures.emplace_back("Caballero",3,2,13,Fire,"Pyroblast",13,1,0);
    creatures.emplace_back("Sard",3,1,30,Earth,"Earth Spike",6,2,0);
    creatures.emplace_back("Languor",4,3,19,Ice,"Frost Bolt",5,4,0);
    creatures.emplace_back("Diallage",3,1,25,Steel,"Metal Claw",7,1,0);
    creatures.emplace_back("Fracedin",4,2,19,Water,"Healing Wave",5,2,1);
    creatures.emplace_back("Velleity",4,2,21,Steel,"Steel Punch",8,1,0);
    creatures.emplace_back("Plegomet",4,5,20,Wind,"Wind Sheer",5,3,0);
    creatures.emplace_back("Summery",4,3,16,Fire,"Fireball",6,2,0);
    creatures.emplace_back("Tableaux",2,1,24,Earth,"Earthquake",10,1,0);
    creatures.emplace_back("Cerise",3,1,14,Ice,"Ice Lance",12,1,0);
    creatures.emplace_back("Firef",3,5,18,Fire,"Flame Shock",5,3,0);
    creatures.emplace_back("Lewic",1,10,19,Wind,"Acid Breath",3,5,0);
    creatures.emplace_back("Gabauc",5,3,18,Earth,"Revitalize",8,1,1);
}

/**
 *
 * @param pname
 * @param pcname
 * @param php
 * @param pchp
 * @param powname
 * @param exp
 * @param expnext
 * @param uses
 * Metoda wyswietla menu walki
 */
void Game::battleScreen(Player pl1, Player pl2) {

    std::cout<<"_____________________________________________\n";
    std::cout<<"You:"<<"\t\t\tEnemy:\n";
    std::cout<<"Name:"<<pl1.v.at(pl1.getPos()).getName()<<"\t\tEnemy Name:"<<pl2.v.at(pl2.getPos()).getName()<<"\n";
    std::cout<<"HP:"<<pl1.v.at(pl1.getPos()).getHp()<<"/"<<pl1.v.at(pl1.getPos()).getMaxHp()<<"\t\tEnemy HP:"<<pl2.v.at(pl2.getPos()).getHp()<<"/"<<pl2.v.at(pl2.getPos()).getMaxHp()<<"\n";
    std::cout<<"EXP: "<<pl1.v.at(pl1.getPos()).getExp()<<"/"<<pl1.v.at(pl1.getPos()).getExpNext()<<"\n";
    std::cout<<"Uses: "<<pl1.v.at(pl1.getPos()).getUses()<<"\n";
    std::cout<<"Element: "<<pl1.v.at(pl1.getPos()).getElement()<<"\t\t"<<"Enemy element: "<<pl2.v.at(pl2.getPos()).getElement()<<"\n";

    std::cout<<"_____________________________________________\n";
    std::cout<<"1.Attack || 2."<<pl1.v.at(pl1.getPos()).getPowName()<<" || 3.Switch || 4.Evolve\n";
}
/**
 *
 * @param v
 * Metoda pyta gracza czy chce kontynuowac gre, czy ja zakonczyc. Jesli chce zakonczyc to zapisuje jego wynik i poziom trudnosci
 */
void Game::roundOver(const std::vector<Creatures>& v) {
    int f;
    inGame=false;
    wins++;
    std::cout<<"You Won this round!\n1.Contunue\n2.Save and exit\n";
    std::cin>>f;
    if(f==2){
        std::fstream fileOut;
        fileOut.open("save.txt",std::ios::out);
        if(fileOut.is_open()){
            fileOut<<wins<<"\n";
            fileOut<<enemyDiff;
            fileOut.close();
            gmcnt=3;
        }
    }

}




