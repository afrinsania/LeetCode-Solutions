class Solution {
    vector<int> parent;

    int findSet(int v) {
        if (v == parent[v]) return v;
        return parent[v] = findSet(parent[v]);
    }

    void unionSets(int a, int b) {
        a = findSet(a);
        b = findSet(b);
        if (a != b) parent[b] = a;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        for (auto& p : pairs) {
            unionSets(p[0], p[1]);
        }

        vector<vector<int>> groups(n);
        for (int i = 0; i < n; i++) {
            groups[findSet(i)].push_back(i);
        }

        for (auto& indices : groups) {
            if (indices.empty()) continue;

            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};