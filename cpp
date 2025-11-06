
---

# main.cpp
```cpp
#include <bits/stdc++.h>
using namespace std;

/**
 * Password Strength Checker (C++17)
 * - Scores password 0–100
 * - Labels: Weak / Moderate / Strong / Very Strong
 * - Gives improvement suggestions
 *
 * NOTE: Educational demo. Not a replacement for enterprise-grade libraries.
 */

// A small set of common passwords (extendable)
static const vector<string> COMMON_PASSWORDS = {
    "123456","123456789","password","12345678","qwerty","1234567","12345",
    "111111","123123","abc123","password1","iloveyou","admin","welcome",
    "monkey","dragon","football","letmein","qwerty123","1q2w3e4r"
};

// Lowercase a string for case-insensitive comparisons
string toLower(string s){
    for (auto &c : s) c = tolower(static_cast<unsigned char>(c));
    return s;
}

// Check if password appears in common list (case-insensitive)
bool isCommonPassword(const string &pwd) {
    string p = toLower(pwd);
    for (const auto &w : COMMON_PASSWORDS) {
        if (p == toLower(w)) return true;
    }
    return false;
}

// Check for character categories
bool hasLower(const string &s){ return any_of(s.begin(), s.end(), ::islower); }
bool hasUpper(const string &s){ return any_of(s.begin(), s.end(), ::isupper); }
bool hasDigit(const string &s){ return any_of(s.begin(), s.end(), ::isdigit); }
bool hasSpecial(const string &s){
    return any_of(s.begin(), s.end(), [](unsigned char c){
        return !isalnum(c);
    });
}

// Detect simple sequential patterns like "abc", "cba", "123", "321" (length >= 3)
bool hasSequentialPattern(const string &s) {
    if (s.size() < 3) return false;
    for (size_t i = 0; i + 2 < s.size(); ++i) {
        int a = static_cast<int>(s[i]);
        int b = static_cast<int>(s[i+1]);
        int c = static_cast<int>(s[i+2]);
        if ((b == a + 1 && c == b + 1) || // ascending
            (b == a - 1 && c == b - 1)) { // descending
            return true;
        }
    }
    return false;
}

// Detect repeated groups like "aaaa", or lots of repeats overall
bool hasTooManyRepeats(const string &s) {
    if (s.empty()) return false;
    // Check for 3+ identical consecutive chars
    int consec = 1;
    for (size_t i = 1; i < s.size(); ++i) {
        consec = (s[i] == s[i-1]) ? consec + 1 : 1;
        if (consec >= 3) return true;
    }
    // Also check overall repeat ratio
    unordered_map<char,int> freq;
    for (char c : s) freq[c]++;
    int maxCount = 0;
    for (auto &kv : freq) maxCount = max(maxCount, kv.second);
    // If one char makes up 40%+ of the password, call it too repetitive
    return (maxCount * 100 / (int)s.size()) >= 40;
}

// Rough entropy-ish bonus based on unique characters
int diversityBonus(const string &s) {
    unordered_set<char> uniq(s.begin(), s.end());
    // Up to +10 points for diversity
    int bonus = min(10, (int)uniq.size() / 3);
    return bonus;
}

// Score calculation
int scorePassword(const string &pwd, vector<string> &suggestions) {
    if (pwd.empty()) {
        suggestions.push_back("Password cannot be empty.");
        return 0;
    }

    int score = 0;

    // 1) Base score from length
    int len = (int)pwd.size();
    if (len >= 16) score += 40;
    else if (len >= 12) score += 30;
    else if (len >= 10) score += 22;
    else if (len >= 8)  score += 15;
    else score += len; // very short passwords get very little

    // 2) Character variety
    bool lower = hasLower(pwd), upper = hasUpper(pwd), digit = hasDigit(pwd), special = hasSpecial(pwd);
    int variety = (int)lower + (int)upper + (int)digit + (int)special;
    score += variety * 10; // up to +40

    // 3) Diversity bonus (unique chars)
    score += diversityBonus(pwd); // up to +10

    // 4) Penalties
    if (isCommonPassword(pwd)) {
        score -= 35;
        suggestions.push_back("Avoid common or leaked passwords.");
    }
    if (hasSequentialPattern(pwd)) {
        score -= 10;
        suggestions.push_back("Avoid common patterns or sequences (e.g., abc, 123).");
    }
    if (hasTooManyRepeats(pwd)) {
        score -= 10;
        suggestions.push_back("Reduce repeated characters.");
    }

    // 5) Suggestions based on missing categories / length
    if (len < 12) suggestions.push_back("Consider increasing length to 12–16+ characters.");
    if (!lower) suggestions.push_back("Add lowercase letters.");
    if (!upper) suggestions.push_back("Add uppercase letters.");
    if (!digit) suggestions.push_back("Add digits.");
    if (!special) suggestions.push_back("Add special characters (e.g., !@#$%).");

    // Clamp score 0..100
    score = max(0, min(100, score));
    return score;
}

string labelStrength(int score) {
    if (score >= 85) return "Very Strong";
    if (score >= 70) return "Strong";
    if (score >= 50) return "Moderate";
    return "Weak";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter a password to evaluate: ";
    string pwd;
    getline(cin, pwd);

    vector<string> suggestions;
    int s = scorePassword(pwd, suggestions);
    string label = labelStrength(s);

    cout << "Score: " << s << "\n";
    cout << "Strength: " << label << "\n";

    if (!suggestions.empty()) {
        cout << "Suggestions:\n";
        // Deduplicate suggestions
        sort(suggestions.begin(), suggestions.end());
        suggestions.erase(unique(suggestions.begin(), suggestions.end()), suggestions.end());
        for (auto &msg : suggestions) {
            cout << " - " << msg << "\n";
        }
    } else {
        cout << "Great job! No immediate improvements suggested.\n";
    }

    return 0;
}
