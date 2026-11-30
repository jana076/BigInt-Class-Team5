// KAN-13: Multiplication Implementation (Candy Hany)
// Note: Integrated into BigInt class inside main.cpp

/*
// Inside class BigInt:
BigInt& BigInt::operator*=(const BigInt& other) {
    if (number == "0" || other.number == "0") {
        number = "0";
        isNegative = false;
        return *this;
    }

    bool resultNegative = (isNegative != other.isNegative);

    int len1 = (int)number.length();
    int len2 = (int)other.number.length();

    // Allocate result array of size (len1 + len2)
    vector<int> result(len1 + len2, 0);

    // Multiply digits from right to left
    for (int i = len1 - 1; i >= 0; i--) {
        for (int j = len2 - 1; j >= 0; j--) {
            int digit1 = number[i] - '0';
            int digit2 = other.number[j] - '0';
            result[i + j + 1] += digit1 * digit2;
        }
    }

    // Handle carry propagation across the result array
    for (int k = len1 + len2 - 1; k > 0; k--) {
        result[k - 1] += result[k] / 10;
        result[k] %= 10;
    }

    // Convert result array back to string, skip leading zeros
    string resStr = "";
    int idx = 0;
    while (idx < (int)result.size() - 1 && result[idx] == 0) {
        idx++;
    }
    while (idx < (int)result.size()) {
        resStr += (char)(result[idx] + '0');
        idx++;
    }

    number = resStr;
    isNegative = resultNegative;
    removeLeadingZeros();

    return *this;
}

// Outside class BigInt:
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    lhs *= rhs;
    return lhs;
}
*/