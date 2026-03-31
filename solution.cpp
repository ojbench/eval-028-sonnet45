#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <vector>
#include <algorithm>

using namespace std;

struct Student {
    string name;
    char gender;
    int class_id;
    int scores[9];
    int avg_score;

    Student() : avg_score(0) {
        for (int i = 0; i < 9; i++) scores[i] = 0;
    }

    void calculate_avg() {
        int sum = 0;
        for (int i = 0; i < 9; i++) {
            sum += scores[i];
        }
        avg_score = sum / 9;
    }
};

struct StudentCmp {
    const unordered_map<string, Student>* students_ptr;

    StudentCmp(const unordered_map<string, Student>* ptr) : students_ptr(ptr) {}

    bool operator()(const string& a, const string& b) const {
        const Student& sa = students_ptr->at(a);
        const Student& sb = students_ptr->at(b);

        // Higher average score ranks higher (comes first)
        if (sa.avg_score != sb.avg_score) {
            return sa.avg_score > sb.avg_score;
        }

        // Compare scores from course 0 to 8
        for (int i = 0; i < 9; i++) {
            if (sa.scores[i] != sb.scores[i]) {
                return sa.scores[i] > sb.scores[i];
            }
        }

        // Compare names lexicographically (smaller name ranks higher)
        return sa.name < sb.name;
    }
};

class StudentManager {
private:
    unordered_map<string, Student> students;
    set<string, StudentCmp>* leaderboard;
    bool started;
    vector<string> ranking_cache;
    bool ranking_valid;

public:
    StudentManager() : leaderboard(nullptr), started(false), ranking_valid(false) {}

    ~StudentManager() {
        if (leaderboard) delete leaderboard;
    }

    void add_student(const string& name, char gender, int class_id, const int scores[9]) {
        if (started) {
            cout << "[Error]Cannot add student now.\n";
            return;
        }

        if (students.find(name) != students.end()) {
            cout << "[Error]Add failed.\n";
            return;
        }

        Student s;
        s.name = name;
        s.gender = gender;
        s.class_id = class_id;
        for (int i = 0; i < 9; i++) {
            s.scores[i] = scores[i];
        }
        s.calculate_avg();

        students[name] = s;
    }

    void start() {
        started = true;
        leaderboard = new set<string, StudentCmp>(StudentCmp(&students));

        for (auto& p : students) {
            leaderboard->insert(p.first);
        }

        update_ranking_cache();
    }

    void update_score(const string& name, int code, int score) {
        if (students.find(name) == students.end()) {
            cout << "[Error]Update failed.\n";
            return;
        }

        // Remove from leaderboard with old value
        leaderboard->erase(name);

        // Update score
        students[name].scores[code] = score;
        students[name].calculate_avg();

        // Insert back with new value
        leaderboard->insert(name);

        // Mark ranking as invalid
        ranking_valid = false;
    }

    void flush() {
        update_ranking_cache();
    }

    void print_list() {
        update_ranking_cache();

        int rank = 1;
        for (const string& name : ranking_cache) {
            const Student& s = students[name];
            cout << rank << " " << s.name << " ";
            cout << (s.gender == 'M' ? "male" : "female") << " ";
            cout << s.class_id << " " << s.avg_score << "\n";
            rank++;
        }
    }

    void query(const string& name) {
        if (students.find(name) == students.end()) {
            cout << "[Error]Query failed.\n";
            return;
        }

        if (!ranking_valid) {
            update_ranking_cache();
        }

        // Find ranking in cache
        for (size_t i = 0; i < ranking_cache.size(); i++) {
            if (ranking_cache[i] == name) {
                cout << "STUDENT " << name << " NOW AT RANKING " << (i + 1) << "\n";
                return;
            }
        }
    }

private:
    void update_ranking_cache() {
        ranking_cache.clear();
        for (const string& name : *leaderboard) {
            ranking_cache.push_back(name);
        }
        ranking_valid = true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    StudentManager manager;
    string command;

    while (cin >> command) {
        if (command == "ADD") {
            string name;
            char gender;
            int class_id;
            int scores[9];

            cin >> name >> gender >> class_id;
            for (int i = 0; i < 9; i++) {
                cin >> scores[i];
            }

            manager.add_student(name, gender, class_id, scores);
        }
        else if (command == "START") {
            manager.start();
        }
        else if (command == "UPDATE") {
            string name;
            int code, score;
            cin >> name >> code >> score;

            manager.update_score(name, code, score);
        }
        else if (command == "FLUSH") {
            manager.flush();
        }
        else if (command == "PRINTLIST") {
            manager.print_list();
        }
        else if (command == "QUERY") {
            string name;
            cin >> name;

            manager.query(name);
        }
        else if (command == "END") {
            break;
        }
    }

    return 0;
}
