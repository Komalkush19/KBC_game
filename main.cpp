#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Question {
    string qno;
    string text;
    string options[4];
    int correctIndex;
    int prize;
};

// Load questions from a file
vector<Question> loadFromFile(const string& filename) {
    vector<Question> qlist;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "❌ Could not open: " << filename << "\n";
        return qlist;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string part;
        Question q;
        int count = 0;
        while (getline(ss, part, '|')) {
            switch (count) {
            case 0: q.qno = part; break;
            case 1: q.text = part; break;
            case 2: q.options[0] = part; break;
            case 3: q.options[1] = part; break;
            case 4: q.options[2] = part; break;
            case 5: q.options[3] = part; break;
            case 6: q.correctIndex = stoi(part); break;
            case 7: q.prize = stoi(part); break;
            }
            count++;
        }
        qlist.push_back(q);
    }
    return qlist;
}

// Pick a random question from a given list of files
Question getRandomQuestion(const vector<string>& fileList) {
    if (fileList.empty()) {
        cerr << "❌ No files provided for this difficulty level.\n";
        exit(1);
    }

    string randomFile = fileList[rand() % fileList.size()];
    vector<Question> questions = loadFromFile(randomFile);

    if (questions.empty()) {
        cerr << "❌ No questions found in: " << randomFile << "\n";
        exit(1);
    }

    return questions[rand() % questions.size()];
}

// Ask the question and check answer
bool askQuestion(const Question& q, int& score) {
    cout << "\n" << q.qno << ": " << q.text << "\n";
    cout << "1. " << q.options[0] << "\n";
    cout << "2. " << q.options[1] << "\n";
    cout << "3. " << q.options[2] << "\n";
    cout << "4. " << q.options[3] << "\n";
    cout << "Prize: ₹" << q.prize << "\n";

    int choice;
    cout << "Your answer (1-4): ";
    cin >> choice;

    if (choice - 1 == q.correctIndex) {
        cout << "✅ Correct! You win ₹" << q.prize << "\n";
        score = q.prize;
        return true;
    }
    else {
        cout << "❌ Wrong! The correct answer was: "
            << q.options[q.correctIndex] << "\n";
        return false;
    }
}

int main() {
    srand(time(0));

    // File names for each difficulty
    vector<string> easyFiles = {
        "Resource Files/questions/easy/art_music.txt",
        "Resource Files/questions/easy/current_affairs.txt",
        "Resource Files/questions/easy/geography.txt",
        "Resource Files/questions/easy/international_history.txt",
        "Resource Files/questions/easy/literature.txt",
        "Resource Files/questions/easy/mythology.txt",
        "Resource Files/questions/easy/nepali_history.txt",
        "Resource Files/questions/easy/science_tech.txt",
        "Resource Files/questions/easy/sports.txt"
    };

    vector<string> mediumFiles = {
        "Resource Files/questions/medium/art_music.txt",
        "Resource Files/questions/medium/current_affairs.txt",
        "Resource Files/questions/medium/geography.txt",
        "Resource Files/questions/medium/international_history.txt",
        "Resource Files/questions/medium/literature.txt",
        "Resource Files/questions/medium/mythology.txt",
        "Resource Files/questions/medium/nepali_history.txt",
        "Resource Files/questions/medium/science_tech.txt",
        "Resource Files/questions/medium/sports.txt"
    };

    vector<string> hardFiles = {
        "Resource Files/questions/hard/art_music.txt",
        "Resource Files/questions/hard/current_affairs.txt",
        "Resource Files/questions/hard/geography.txt",
        "Resource Files/questions/hard/international_history.txt",
        "Resource Files/questions/hard/literature.txt",
        "Resource Files/questions/hard/mythology.txt",
        "Resource Files/questions/hard/nepali_history.txt",
        "Resource Files/questions/hard/science_tech.txt",
        "Resource Files/questions/hard/sports.txt"
    };

    int score = 0;

    cout << "🎯 Welcome to KBC!\n";

    // Round 1: Easy
    for (int i = 0; i < 5; i++) {
        Question q = getRandomQuestion(easyFiles);
        if (!askQuestion(q, score)) {
            cout << "\nGame Over! You won ₹" << score << "\n";
            return 0;
        }
    }

    // Round 2: Medium
    for (int i = 0; i < 5; i++) {
        Question q = getRandomQuestion(mediumFiles);
        if (!askQuestion(q, score)) {
            cout << "\nGame Over! You won ₹" << score << "\n";
            return 0;
        }
    }

    // Round 3: Hard
    for (int i = 0; i < 5; i++) {
        Question q = getRandomQuestion(hardFiles);
        if (!askQuestion(q, score)) {
            cout << "\nGame Over! You won ₹" << score << "\n";
            return 0;
        }
    }

    cout << "\n🏆 Congratulations! You are the Crorepati! Final Prize: ₹" << score << "\n";
    return 0;
}
