// Big Integer Addition
string findSum(string str1, string str2) {
    if(str1.length() > str2.length()) swap(str1, str2);
    string str = "";
    int n1 = str1.length(), n2 = str2.length();
    reverse(str1.begin(), str1.end());
    reverse(str2.begin(), str2.end());
    int carry = 0;
    for(int i = 0; i < n1; i++) {
        int sum = (str1[i]-'0') + (str2[i]-'0') + carry;
        str.push_back(sum % 10 + '0');
        carry = sum / 10;
    }
    for(int i = n1; i < n2; i++) {
        int sum = (str2[i]-'0') + carry;
        str.push_back(sum % 10 + '0');
        carry = sum / 10;
    }
    if(carry) str.push_back(carry + '0');
    reverse(str.begin(), str.end());
    return str;
}
// Big Integer Comparison
int compare(string str1, string str2) {
    int n1 = str1.length(), n2 = str2.length();
    if(n1 < n2) return -1;
    if(n2 < n1) return 1;
    for(int i = 0; i < n1; i++) {
        if(str1[i] < str2[i]) return -1;
        else if(str1[i] > str2[i]) return 1;
    }
    return 0;
} // 0 equal, 1 str1>str2, -1 str1<str2
// Big Integer Subtraction (str1 >= str2)
string findDiff(string str1, string str2) {
    if(compare(str1, str2) < 0) return "-" + findDiff(str2, str1);
    reverse(str1.begin(), str1.end());
    reverse(str2.begin(), str2.end());
    string str = "";
    int n1 = str1.size(), n2 = str2.size(), borrow = 0;
    for(int i = 0; i < n1; i++) {
        int sub = (str1[i]-'0') - borrow;
        if(i < n2) sub -= str2[i]-'0';
        if(sub < 0) sub += 10, borrow = 1;
        else borrow = 0;
        str.push_back(sub + '0');
    }
    while(str.size() > 1 && str.back() == '0') str.pop_back();
    reverse(str.begin(), str.end());
    return str;
}