#include <menu.hpp>
#include <league.hpp>

void display_options()
{
    cout<<"What do you want to see?"<<endl;
    cout<<"----------"<<endl;
    cout<<"1. Standings."<<endl;
    cout<<"2. Last 5 fixtures from a club."<<endl;
    cout<<"3. Upcoming 5 fixtures from a club."<<endl;
    cout<<"4. Top 10 players with most goals."<<endl;
    cout<<"5. Top 10 players with most assists."<<endl;
    cout<<"----------"<<endl;
}

void menu(){
    int option;
    cout<<"----------"<<endl;
    cout<<"Thanks for using FootCLI!"<<endl;
    cout<<"----------"<<endl;
    League league;
    league.initialize();
    league.show_league();

    cout<<"----------"<<endl;
    cout<<"Choose a league: ";
    cin>>option;
    cout<<"----------"<<endl;

    switch(option)
    {
        case 1:
            display_options();
            league.standings("PD");

        case 2:
            display_options();
            league.standings("PL");
            
    }

}

