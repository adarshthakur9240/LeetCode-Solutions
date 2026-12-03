class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; ++i)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> item(n), grp(m), members(m);
        vector<int> id(n, 0), gd(m, 0);

        for (int i = 0; i < n; ++i) {
            members[group[i]].push_back(i);

            for (int p : beforeItems[i]) {
                if (group[p] == group[i]) {
                    item[p].push_back(i);
                    ++id[i];
                } else {
                    grp[group[p]].push_back(group[i]);
                    ++gd[group[i]];
                }
            }
        }

        vector<int> gq;
        gq.reserve(m);

        for (int i = 0; i < m; ++i)
            if (!gd[i]) gq.push_back(i);

        vector<int> ans;
        ans.reserve(n);

        for (int h = 0; h < (int)gq.size(); ++h) {
            int g = gq[h];

            vector<int> q;
            q.reserve(members[g].size());

            for (int u : members[g])
                if (!id[u]) q.push_back(u);

            int cnt = 0;

            for (int j = 0; j < (int)q.size(); ++j) {
                int u = q[j];
                ans.push_back(u);
                ++cnt;

                for (int v : item[u])
                    if (--id[v] == 0) q.push_back(v);
            }

            if (cnt != (int)members[g].size())
                return {};

            for (int v : grp[g])
                if (--gd[v] == 0) gq.push_back(v);
        }

        return (int)ans.size() == n ? ans : vector<int>();
    }
};