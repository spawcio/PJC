#include <iostream>
#include "Game.h"
#include "Player.h"
#include "fstream"

int main() {
    srand(time(nullptr));
    int cnt=0,act=0, temppos,pcdeath,pldeath,choice;
    double eleStrPl,eleStrPC;
    Game game;
    game.initialize();
    Player player;
    std::cout<<"1.New Game\n";
    std::cout<<"2.Continue\n";
menu:
    std::cin>>choice;
    std::ifstream fileIn;
    switch (choice) {
        case 1:
            game.diffChoice();
            break;
        case 2:
            fileIn.open("save.txt", std::ios::in);
            if (fileIn.is_open()) {
                int line, line1;
                while (fileIn >> line && fileIn >> line1) {
                    game.wins = line;
                    game.enemyDiff = line1;
                }
                fileIn.close();
            }
            break;
        default:
            std::cout<<"This option does not exist!\n";
            goto menu;
            break;
    }

    std::cout<<"Choose 6 creatures for your team:\n";
    for (int i = 0; i < 15; ++i) {
        std::cout << i + 1 << "." << game.creatures.at(i).getName() << "\n";
    }
    while(cnt!=6) {
        int pos;
        std::cin>>pos;
        if(pos<=15) {
            player.add(game.creatures.at(pos - 1));
            cnt++;
        }else
            std::cout<<"That creature does not exist!\n";
    }
    std::cout<<std::string(50,'\n');
    while(game.gmcnt!=4) {
        cnt = 0;
        Player pc;
        while (cnt != game.getEnemyDiff()) {
            pc.add(game.creatures.at((rand() % 15)));
            cnt++;
        }
        pc.setPos(0);

        pcdeath=0;
        pldeath=0;
        while (game.inGame) {
            eleStrPl=player.v.at(player.getPos()).checkEle(pc.v.at(pc.getPos()));
            eleStrPC=pc.v.at(pc.getPos()).checkEle(player.v.at(player.getPos()));
action:
            Game::battleScreen(player, pc);

            if(player.v.at(player.getPos()).getHp()>0) {
                std::cin >> act;
                std::cout<<std::string(50,'\n');
                player.action(pc.v.at(pc.getPos()), player.getPos(), eleStrPl, act);
                if (!player.isHasMoved())
                    goto action;
            }else{
                std::cout<<player.v.at(player.getPos()).getName()<<" has fainted!\nChoose some other creature!\n";
                pldeath++;
                for (int i = 0; i < player.v.size(); ++i) {
                    if(player.v.at(i).getHp()<=0)
                        std::cout<<i+1<<"."<<player.v.at(i).getName()<<" !FAINTED!\n";
                    else
                        std::cout<<i+1<<"."<<player.v.at(i).getName()<<"\n";
                }
death:
                std::cin>>temppos;
                if(temppos<player.v.size()+1) {
                    if (player.v.at(temppos-1).getHp() <= 0) {
                        std::cout << "You have to choose a creature that has not fainted!\n";
                        goto death;
                    } else
                        player.setPos(temppos-1);
                }else {
                    std::cout<<"You have to choose a creature that has not fainted!\n";
                    goto death;
                }
            }
pcact:
            if(pc.v.at(pc.getPos()).getHp()>0) {
                if(pc.v.at(pc.getPos()).getUses()!=0)
                act=(rand()%2)+1;
                else
                    act=1;
                pc.action(player.v.at(player.getPos()), pc.getPos(), eleStrPC, act);
                if (!pc.isHasMoved())
                    goto pcact;
            }else{
                std::cout<<pc.v.at(pc.getPos()).getName()<<" has fainted!\n";
                pcdeath++;
                player.v.at(player.getPos()).setExp(player.v.at(player.getPos()).getExp()+25);
pcchoose:
                if(pcdeath!=game.getEnemyDiff()) {
                    temppos = (rand() % (pc.v.size()));
                    if (temppos != pc.v.size()) {
                        if (pc.v.at(temppos).getHp() <= 0) {
                            goto pcchoose;
                        } else
                            pc.setPos(temppos);
                    }
                }
            }


            if (pldeath==6) {
                std::cout<<"YOU LOST!\n";
                game.inGame = false;
                game.gmcnt=3;
            }
            if(pcdeath==game.getEnemyDiff()){
                for (auto & i : player.v) {
                    i.setHp(i.getMaxHp());
                }
                game.roundOver(player.v);
            }
        }
        game.gmcnt++;
        game.inGame=true;
    }



    return 0;
}
