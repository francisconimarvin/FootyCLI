#include <menu.hpp>
#include <league.hpp>

void menu(){
    int option;
    cout<<"----------"<<endl;
    cout<<"Thanks for using FootCLI!"<<endl;
    cout<<"----------"<<endl;
    cout<<"Choose a league:"<<endl;
    cout<<"----------"<<endl;
    League league;
    league.initialize();
    league.show_league();

    cin>>option;

}

