// Ternary Search Template
double left = 0, right = 1e8;
// unimodal function: exactly one minima or maxima
while(fabs(right - left) > eps){
    double m1 = left + (right - left) / 3;
    double m2 = right - (right - left) / 3;
    double f1 = 0, f2 = 0;
    for(int i = 0; i < n; i++){
        f1 = max(f1, t[i] + fabs(x[i] - m1));
        f2 = max(f2, t[i] + fabs(x[i] - m2));
    } // ........min........
    if(f1 > f2) left = m1;
    else if(f1 < f2) right = m2;
    else left = m1, right = m2;
}
// Generate all permutations of a string
set <string> getPerm(string s) {
    int n = s.size();
    vector<int> v(n);
    for(int i = 0; i < n; i++) v[i] = i;
    set <string> st;
    do{
        string ss = s;
        // cout << ss << " ";
        for(int i = 0; i < n; i++){
            ss[i] = s[v[i]];
        }
        st.insert(ss);
    } while (next_permutation(v.begin(), v.end()));
    return st;
}
// N-Queens Problem
bool place(vector <int> &x, int row, int col) {
    for(int j = 0; j < row; j++){
        if(x[j] == col || abs(x[j] - col) == abs(row - j)) return false;
    }
    return true;
}
void NQueens(vector <int> &x, int row, int n) {
    for(int col = 0; col < n; col++){
        if(place(x, row, col)){
            x[row] = col;
            if(row == n - 1) ans.push_back(x);
            else NQueens(x, row + 1, n);
        }
    }
}