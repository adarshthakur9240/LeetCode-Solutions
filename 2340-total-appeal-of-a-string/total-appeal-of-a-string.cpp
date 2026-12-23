class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        vector<int>lastIdx(26,0);
        long long curr = 0;
        long long ans = 0;

        for(int i=0;i<n;i++){
            int idx = s[i] - 'a';
            curr += i - lastIdx[idx] + 1;
            ans += curr;
            lastIdx[idx] = i + 1;
        }
        return ans;
    }
};