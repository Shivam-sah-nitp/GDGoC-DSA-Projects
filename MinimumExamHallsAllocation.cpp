#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

int get_minimum_exam_halls(int N, vector<vector<int>> intervals) {
    vector<pair<int, int>> events;
    events.reserve(N*2);

    for (int i=0; i<N; i++) {
        int start = intervals[i][0], end = intervals[i][1];
        events.push_back({start, 1});
        events.push_back({end, -1});
    }

    sort(events.begin(), events.end());
    int min_halls_needed = 0, curr_ongoing_exams = 0;

    for (pair<int, int> &event : events) {
        curr_ongoing_exams += event.second;
        min_halls_needed = max(min_halls_needed, curr_ongoing_exams);
    }
    return min_halls_needed;
}

int main() {
    cout << get_minimum_exam_halls(4, {{900, 1030}, {930, 1130}, {1000, 1200}, {1100, 1300}}) << "\n";
    cout << get_minimum_exam_halls(3, {{900, 1000}, {1000, 1100}, {1100, 1200}}) << "\n";
    return 0;
}