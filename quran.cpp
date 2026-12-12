#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <utility>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Key = (surah number, ayah number), Value = text of that ayah
typedef map<pair<int, int>, string> QuranMap;

// Loads a Tanzil-style file where each line looks like: surah|ayah|text
bool loadFile(const string& filename, QuranMap& data) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open '" << filename << "'.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        // Skip empty lines and comment lines
        if (line.empty() || line[0] == '#') continue;

        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        try {
            int surah = stoi(line.substr(0, p1));
            int ayah  = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            data[{surah, ayah}] = line.substr(p2 + 1);
        } catch (...) {
            continue;
        }
    }
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    QuranMap arabic, urdu;
    if (!loadFile("quran.txt", arabic) || !loadFile("urdu.txt", urdu)) {
        return 1;
    }

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        int surah, ayah;

        cout << "Enter surah number (1-114): ";
        cin >> surah;
        if (cin.fail() || surah < 1 || surah > 114) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid surah number.\n";
            continue;
        }

        cout << "Enter ayah number: ";
        cin >> ayah;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid ayah number.\n";
            continue;
        }

        auto key = make_pair(surah, ayah);
        if (arabic.find(key) == arabic.end() || urdu.find(key) == urdu.end()) {
            cout << "This ayah does not exist in this surah.\n";
        } else {
            cout << "Found Surah " << surah << ", Ayah " << ayah
                 << ". Opening output.html in your browser.\n";

            // Write the result to an HTML file so Arabic/Urdu display correctly
            ofstream out("output.html");
            out << "<!DOCTYPE html><html><head><meta charset='UTF-8'>"
                << "<style>"
                << "body{font-family:'Traditional Arabic','Noto Naskh Arabic','Jameel Noori Nastaleeq',serif;"
                << "background:#f7f3e8;max-width:800px;margin:40px auto;padding:20px;}"
                << ".ar{font-size:36px;direction:rtl;text-align:right;line-height:2.2;}"
                << ".ur{font-size:26px;direction:rtl;text-align:right;line-height:2.2;color:#234;}"
                << "h3{font-family:sans-serif;color:#555;}"
                << "</style></head><body>"
                << "<h3>Surah " << surah << " - Ayah " << ayah << "</h3>"
                << "<div class='ar'>" << arabic[key] << "</div><hr>"
                << "<div class='ur'>" << urdu[key] << "</div>"
                << "</body></html>";
            out.close();

#ifdef _WIN32
            system("start output.html");
#endif
        }

        cout << "Look up another ayah? (y/n): ";
        cin >> again;
    }

    return 0;
}