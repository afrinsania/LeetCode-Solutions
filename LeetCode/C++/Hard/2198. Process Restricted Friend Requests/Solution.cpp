using namespace std;

class Solution {
    vector<int> parent;

    int findSet(int x) {
        if (parent[x] == x) return x;
        return parent[x] = findSet(parent[x]);
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = findSet(req[0]);
            int rootV = findSet(req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool possible = true;
            for (const auto& res : restrictions) {
                int rootX = findSet(res[0]);
                int rootY = findSet(res[1]);

                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                parent[rootU] = rootV;
            }
            result.push_back(possible);
        }

        return result;
    }
};