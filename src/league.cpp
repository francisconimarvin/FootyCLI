#include "league.hpp"

void League::add_league(int id, string name) {
    league[id] = name;
    insertion_order.push_back(id);
}

void League::initialize() {
    add_league(140, "LaLiga");
    add_league(39, "Premier League");
    add_league(78, "Bundesliga");
    add_league(88, "Eredivisie");
    add_league(135, "Serie A");
    add_league(61, "Ligue 1");
    add_league(2, "UEFA Champions League");
}

void League::show_league() {
    for (size_t i = 0; i < insertion_order.size(); ++i) {
        int id = insertion_order[i];
        cout << (i + 1) << ". " << league.at(id) << endl;
    }
}
