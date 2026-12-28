// Finds submissions received in the final 60 seconds before the deadline.
// All times are server times in milliseconds.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Submission {
    string student;
    long long receivedAt;
};

const long long WINDOW = 60 * 1000;

// A submission received exactly at the deadline is on time.
string getStatus(long long receivedAt, long long deadline) {
    return receivedAt <= deadline ? "On time" : "Late";
}

vector<Submission> finalMinute(const vector<Submission> &all, long long deadline) {
    vector<Submission> result;
    for (const Submission &s : all) {
        if (s.receivedAt >= deadline - WINDOW && s.receivedAt <= deadline) {
            result.push_back(s);
        }
    }
    // Latest submission first
    sort(result.begin(), result.end(), [](const Submission &a, const Submission &b) {
        return a.receivedAt > b.receivedAt;
    });
    return result;
}

long long timeMs(int h, int m, int s, int ms) {
    return ((h * 60LL + m) * 60 + s) * 1000 + ms;
}

int main() {
    long long deadline = timeMs(23, 59, 0, 0);
    vector<Submission> all = {
        {"Anna", timeMs(23, 57, 59, 999)},
        {"Janis", timeMs(23, 58, 0, 0)},
        {"Liga", timeMs(23, 59, 0, 0)},
        {"Peteris", timeMs(23, 59, 0, 1)},
    };

    vector<Submission> result = finalMinute(all, deadline);
    assert(result.size() == 2);
    assert(result[0].student == "Liga");
    assert(result[1].student == "Janis");
    assert(getStatus(all[0].receivedAt, deadline) == "On time");
    assert(getStatus(all[2].receivedAt, deadline) == "On time");
    assert(getStatus(all[3].receivedAt, deadline) == "Late");
    assert(finalMinute({}, deadline).empty());
    cout << "All deadline filter tests passed" << endl;
    return 0;
}
