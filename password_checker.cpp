#include <iostream>
#include <string>
using namespace std;

// Function to check password strength
void checkStrength(string password) {
    int length = password.length();
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = true;
        else if (islower(password[i])) hasLower = true;
        else if (isdigit(password[i])) hasDigit = true;
        else hasSpecial = true;
    }

    int score = 0;
    if (length >= 8) score++;
    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    cout << "\nPassword Analysis:\n";

    if (score <= 2) {
        cout << "Strength: Weak ❌\n";
    } else if (score == 3 || score == 4) {
        cout << "Strength: Medium ⚠️\n";
    } else {
        cout << "Strength: Strong ✅\n";
    }

    // Suggestions
    cout << "\nSuggestions:\n";
    if (length < 8) cout << "- Use at least 8 characters\n";
    if (!hasUpper) cout << "- Add uppercase letters\n";
    if (!hasLower) cout << "- Add lowercase letters\n";
    if (!hasDigit) cout << "- Include numbers\n";
    if (!hasSpecial) cout << "- Use special characters (!@#$ etc)\n";
}

int main() {
    string password;

    cout << "Enter your password: ";
    cin >> password;

    checkStrength(password);

    return 0;
}