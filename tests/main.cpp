#include "league.hpp"
#include <iostream>

int main() {
    League leagues;

    leagues.initialize();

    leagues.show_league();

    cout<<"Test completed without errors!"<<endl;
    return 0;
}
