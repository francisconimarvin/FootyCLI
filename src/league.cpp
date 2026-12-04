#include "league.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <iomanip>

using json = nlohmann::json;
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

// Get the standings

size_t WriteCallback(void* contents, size_t size,
        size_t nmemb, string* response)
{
    size_t total = size * nmemb;
    response->append((char*)contents, total);
    return total;
}

string get_api_key()
{
    ifstream file(".env");
    string line;
    while (getline(file, line)) {
        if (line.find("API_FOOTBALL_KEY=") == 0) {
            return line.substr(17);
        }
    }

    return "";
}


size_t utf8_length(const string& str) {
    size_t count = 0;

    for (unsigned char c : str) {
        if ((c & 0xC0) != 0x80)
            count++;
    }

    return count;
}

void print_field(string value, size_t width) {
    cout << value;

    size_t len = utf8_length(value);

    if (len < width)
        cout << string(width - len, ' ');
}

void League::standings(string league_id)
{
    CURL* curl = curl_easy_init();

    if (!curl) return;

    string url = "https://api.football-data.org/v4/competitions/"
        + league_id
        + "/standings/?season=2026";

    string response;
    struct curl_slist* headers = nullptr;
    string api_key = get_api_key();

    headers = curl_slist_append(
            headers,
            ("X-Auth-Token: " + api_key).c_str()
            );

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);



    if (res == CURLE_OK) {
        try {
            json data = json::parse(response);
            auto table = data["standings"][0]["table"];

            cout << "\n";
            cout << "==================== LA LIGA ====================\n\n";

            cout << left;
            cout << setw(5) << "#";
            print_field("EQUIPO", 38);

            cout << right
                << setw(5) << "PTS"
                << setw(5) << "GF"
                << setw(5) << "GC"
                << setw(5) << "GD"
                << "\n";

            cout << string(58, '-') << "\n";

            for (const auto& team : table) {
                cout << left
                    << setw(5) << team["position"].get<int>();

                print_field(team["team"]["name"].get<string>(), 38);

                cout << right
                    << setw(5) << team["points"].get<int>()
                    << setw(5) << team["goalsFor"].get<int>()
                    << setw(5) << team["goalsAgainst"].get<int>()
                    << setw(5) << team["goalDifference"].get<int>()
                    << "\n";
            }

        } catch (const json::exception& e) {
            cerr << "JSON parsing error: " << e.what() << endl;
        }

    } else {
        cerr << curl_easy_strerror(res) << endl;
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
}

