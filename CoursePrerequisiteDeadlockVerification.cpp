#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class CourseCatalog {
public:
    bool canCompleteCourses(int n, vector<vector<int>> prerequisites) {
        vector<vector<int>> graph(n);
        vector<int> indegree(n, 0);

        for (vector<int> &edge : prerequisites) {
            int a = edge[1], b = edge[0];
            graph[a].push_back(b);
            indegree[b]++;
        }

        queue<int> schedule;
        for (int i=0; i<n; i++) {
            if (indegree[i] == 0) {
                schedule.push(i);
            }
        }

        int courses_covered = 0;
        while (!schedule.empty()) {
            int curr_course = schedule.front();
            schedule.pop();
            courses_covered++;

            for (int next_course : graph[curr_course]) {
                if (--indegree[next_course] == 0) {
                    schedule.push(next_course);
                }
            }
        }
        return courses_covered == n;
    }
};

int main() {
    CourseCatalog cc;
    cout << cc.canCompleteCourses(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}) << "\n";
    cout << cc.canCompleteCourses(3, {{0, 1}, {1, 2}, {2, 0}}) << "\n";
    return 0;
}