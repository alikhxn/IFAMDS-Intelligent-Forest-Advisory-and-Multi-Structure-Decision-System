/*
 Is file mein hamara main function hai. Yahan se poora IFAMDS (Forest Advisory System) start hota hai.
 Ek chota sa banner print hota hai aur phir main menu run ho jata hai. Baki sab kaam menu ke andar se hote hain.
 */

#include "menu.h"

int main() {
    cout<<endl;
    
    // starting banner
    cout<<"  ______________________________________________________"<<endl;
    cout<<"  |                                                    |"<<endl;
    cout<<"  |            IFAMDS - Forest Advisory System         |"<<endl;
    cout<<"  |   Intelligent Forest Advisory and Multi-Structure  |"<<endl;
    cout<<"  |                  Decision System                   |"<<endl;
    cout<<"  |                                                    |"<<endl;
    cout<<"  |                  Ali Khan 24i00069                 |"<<endl;
    cout<<"  |                  Ali Bin  24i00021                 |"<<endl;
    cout<<"  |____________________________________________________|"<<endl;
    cout<<endl;

    // menu ka object
    Menu menu;
    
    // start project
    menu.run();

    return 0; // end project
}
