// O(|text| + |pattern|). Overlaps count.
// Empty pattern matches every boundary.
struct KMP {
    string p;
    vector<int> lps;
    int m;

    KMP(const string& pattern) : p(pattern) {
        m = p.size();
        lps.resize(m);
        for(int i = 1; i < m; i++)
            lps[i] = advance(lps[i-1], p[i]);
    }
    // j = matched length before reading c.
    int advance(int j, char c) const {
        if(!m) return 0;
        if(j == m) j = lps[j-1];
        while(j && p[j] != c) j = lps[j-1];
        if(p[j] == c) j++;
        return j;
    }
    vector<int> findAll(const string& s) const {
        vector<int> ans;
        if(!m) ans.push_back(0);
        int j = 0;
        for(int i = 0; i < (int)s.size(); i++){
            j = advance(j, s[i]);
            if(j == m) ans.push_back(i-m+1);
        }
        return ans; // 0-based starts
    }
    int count(const string& s) const {
        int j = 0, ans = (m == 0);
        for(char c : s){
            j = advance(j, c);
            if(j == m) ans++;
        }
        return ans;
    }
    // Longest prefix of p that is a suffix of s.
    int longestPrefixAtEnd(const string& s) const {
        int j = 0;
        for(char c : s) j = advance(j, c);
        return j;
    }
    int smallestPeriod() const { // partial last copy OK
        return m ? m - lps.back() : 0;
    }
};