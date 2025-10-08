#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>    
#include <algorithm> 

using namespace std;

class Dictionary {
private:
    map<string, string> words;
    string filename;
// Remove Whitespaces
    static string ltrim(const string& s) {
        size_t i = 0;
        while (i < s.size() && isspace(static_cast<unsigned char>(s[i]))) ++i;
        return s.substr(i);
    }
    static string rtrim(const string& s) {
        if (s.empty()) return s;
        size_t i = s.size();
        while (i > 0 && isspace(static_cast<unsigned char>(s[i - 1]))) --i;
        return s.substr(0, i);
    }
    static string trim(const string& s) { return rtrim(ltrim(s)); }

public:
    Dictionary(const string& file) : filename(file) {
        loadFromCurrentFile();
    }

    // Core ops
    void addWord(const string& word, const string& definition) {
        if (word.empty()) {
            cout << "Cannot add an empty word." << endl;
            return;
        }
        words[word] = definition;
        cout << "Added \"" << word << "\"." << endl;
        saveToFile();
    }

    void getDefinition(const string& word) const {
        auto it = words.find(word);
        if (it != words.end()) {
            cout << word << ": " << it->second << endl;
        } else {
            cout << "\"" << word << "\" not found." << endl;
        }
    }

    void showDictionary() const {
        if (words.empty()) {
            cout << "No words added." << endl;
            return;
        }
        cout << "Contents of Dictionary:" << endl;
        for (const auto& pair : words) {
            cout << pair.first << " -> " << pair.second << endl;
        }
    }

    void removeWord(const string& word) {
        auto it = words.find(word);
        if (it != words.end()) {
            words.erase(it);
            cout << "Removed \"" << word << "\"." << endl;
            saveToFile();
        } else {
            cout << "\"" << word << "\" not in dictionary." << endl;
        }
    }

    void searchByPrefix(const string& prefix) const {
        if (prefix.empty()) {
            cout << "Prefix cannot be empty." << endl;
            return;
        }
        auto it = words.lower_bound(prefix);
        bool found = false;
        while (it != words.end() && it->first.rfind(prefix, 0) == 0) {
            cout << it->first << " -> " << it->second << endl;
            ++it;
            found = true;
        }
        if (!found) {
            cout << "No words found starting with \"" << prefix << "\"." << endl;
        }
    }

    // File controls 
    bool loadFromFile(const string& newFile) {
        filename = newFile;
        return loadFromCurrentFile();
    }

    bool saveToFile() const {
        ofstream outfile(filename);
        if (!outfile.is_open()) {
            cout << "Failed to open \"" << filename << "\" for writing." << endl;
            return false;
        }
        for (const auto& pair : words) {
            outfile << pair.first << ":" << pair.second << "\n";
        }
        cout << "Saved to \"" << filename << "\"." << endl;
        return true;
    }

    string currentFile() const { return filename; }

private:
    bool loadFromCurrentFile() {
        words.clear();

        ifstream infile(filename);
        if (!infile.is_open()) {
            cout << "No existing file \"" << filename << "\" found. Starting fresh." << endl;
            return false;
        }

        string line;
        size_t lineNo = 0;
        while (getline(infile, line)) {
            ++lineNo;
            if (line.empty()) continue;

            size_t p = line.find(':');
            if (p == string::npos) continue;

            string word = trim(line.substr(0, p));
            string definition = trim(line.substr(p + 1));
            if (!word.empty())
                words[word] = definition;
        }

        cout << "Loaded " << words.size() << " entr"
             << (words.size() == 1 ? "y" : "ies")
             << " from \"" << filename << "\"." << endl;
        return true;
    }
};

static void clear_stdin_line() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main(int argc, char* argv[]) {
    string initialFile = "dictionary.txt";
    if (argc > 1) initialFile = argv[1];

    Dictionary genZ(initialFile);

    int choice = 0;
    string word, definition, filepath;

    do {
        cout << "\n=== Dictionary Tool === (currently loaded: " << genZ.currentFile() << ")\n"; // Navigation menu for program
        cout << "[1] Show all contents\n"; 
        cout << "[2] Search word(s)\n"; // Finds exact match or closest match
        cout << "[3] Add new word\n";
        cout << "[4] Remove word\n";
        cout << "[5] Save to current file\n";
        cout << "[6] Load from file (choose file)\n";
        cout << "[7] Exit Program\n";
        cout << "Please select Menu Option: ";

        if (!(cin >> choice)) {
            cin.clear();
            clear_stdin_line();
            cout << "Input not recognized. Try again.\n";
            continue;
        }2
        clear_stdin_line();

        switch (choice) {
        case 1:
            genZ.showDictionary();
            break;

        case 2:
            cout << "Enter word or prefix to search: ";
            getline(cin, word);

            cout << "\nExact match:\n";
            genZ.getDefinition(word);

            cout << "\nPrefix matches:\n";
            genZ.searchByPrefix(word);
            break;

        case 3:
            cout << "Enter new word: ";
            getline(cin, word);
            cout << "Enter definition: ";
            getline(cin, definition);
            genZ.addWord(word, definition);
            break;

        case 4:
            cout << "Enter word to remove: ";
            getline(cin, word);
            genZ.removeWord(word);
            break;

        case 5:
            genZ.saveToFile();
            break;

        case 6:
            cout << "Enter file name or path to load (ex: dictionary.txt or C:\\\\path\\\\file.txt): ";
            getline(cin, filepath);
            if (!filepath.empty()) genZ.loadFromFile(filepath);
            else cout << "File path null\n";
            break;

        case 7:
            cout << "Exiting program!\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}
