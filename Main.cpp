#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class BigInt {
    string number;    // Stores the number as a string
    bool isNegative;  // True if number is negative

    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros() {
        int i = 0;
        while (i < (int)number.length() && number[i] == '0') {
            i++;
        }
        number.erase(0, i);

        if (number == "") {
            number = "0";
        }
        if (number == "0") {
            isNegative = false;
        }
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt& other) const {
        if (number.length() > other.number.length()) {
            return 1;
        }
        if (number.length() < other.number.length()) {
            return -1;
        }

        if (number > other.number) {
            return 1;
        }
        if (number < other.number) {
            return -1;
        }
        return 0;
    }

    static int compareStrings(const string& a, const string& b) {
        if (a.length() > b.length()) return 1;
        if (a.length() < b.length()) return -1;
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }

    static string subtractStrings(const string& a, const string& b) {
        string res = a;
        int borrow = 0;
        int j = (int)b.length() - 1;
        for (int i = (int)a.length() - 1; i >= 0; i--) {
            int d = (a[i] - '0') - borrow;
            if (j >= 0) {
                d -= (b[j] - '0');
                j--;
            }
            if (d < 0) {
                d += 10;
                borrow = 1;
            }
            else {
                borrow = 0;
            }
            res[i] = d + '0';
        }
        int k = 0;
        while (k < (int)res.length() - 1 && res[k] == '0') {
            k++;
        }
        return res.substr(k);
    }

    static void divideStrings(const string& dividend, const string& divisor,
                              string& q, string& r) {
        q = "";
        r = "0";
        for (int i = 0; i < (int)dividend.length(); i++) {
            if (r == "0") {
                r = string(1, dividend[i]);
            }
            else {
                r += dividend[i];
            }

            int cnt = 0;
            while (compareStrings(r, divisor) >= 0) {
                r = subtractStrings(r, divisor);
                cnt++;
            }
            q += (char)(cnt + '0');
        }
        int k = 0;
        while (k < (int)q.length() - 1 && q[k] == '0') {
            k++;
        }
        q = q.substr(k);
    }

public:
    // Default constructor - initialize to zero
    BigInt() {
        number = "0";
        isNegative = false;
    }

    // Constructor from 64-bit integer
    BigInt(int64_t value) {
        if (value == 0) {
            number = "0";
            isNegative = false;
        }
        else if (value < 0) {
            isNegative = true;
            if (value == INT64_MIN) {
                number = "9223372036854775808";
            }
            else {
                number = to_string(-value);
            }
        }
        else {
            isNegative = false;
            number = to_string(value);
        }
    }

    // Constructor from string representation
    BigInt(const string& str) {
        if (str == "") {
            number = "0";
            isNegative = false;
            return;
        }

        if (str[0] == '-') {
            isNegative = true;
            number = str.substr(1);
        }
        else if (str[0] == '+') {
            isNegative = false;
            number = str.substr(1);
        }
        else {
            isNegative = false;
            number = str;
        }
        removeLeadingZeros();
    }

    // Copy constructor
    BigInt(const BigInt& other) {
        number = other.number;
        isNegative = other.isNegative;
    }

    // Destructor
    ~BigInt() {
    }

    // Assignment operator
    BigInt& operator=(const BigInt& other) {
        if (this == &other) {
            return *this;
        }
        number = other.number;
        isNegative = other.isNegative;
        return *this;
    }

    // Unary negation operator (-x)
    BigInt operator-() const {
        BigInt result;
        result.number = number;
        if (number == "0") {
            result.isNegative = false;
        }
        else {
            result.isNegative = !isNegative;
        }
        return result;
    }

    // Unary plus operator (+x)
    BigInt operator+() const {
        BigInt result;
        result.number = number;
        result.isNegative = isNegative;
        return result;
    }

    // Addition assignment operator (x += y)
    BigInt& operator+=(const BigInt& other) {
        string a = number;
        string b = other.number;

        bool signA = isNegative;
        bool signB = other.isNegative;

        if (signA == signB) {
            string result = "";
            int carry = 0;

            int i = (int)a.length() - 1;
            int j = (int)b.length() - 1;

            while (i >= 0 || j >= 0 || carry) {
                int sum = carry;

                if (i >= 0) {
                    sum += a[i] - '0';
                    i--;
                }

                if (j >= 0) {
                    sum += b[j] - '0';
                    j--;
                }

                result = char(sum % 10 + '0') + result;
                carry = sum / 10;
            }

            number = result;
            isNegative = signA;
        }
        else {
            int comparison = compareMagnitude(other);

            if (comparison == 0) {
                number = "0";
                isNegative = false;
            }
            else {
                string larger, smaller;

                if (comparison > 0) {
                    larger = a;
                    smaller = b;
                    isNegative = signA;
                }
                else {
                    larger = b;
                    smaller = a;
                    isNegative = signB;
                }

                string result = "";
                int borrow = 0;

                int i = (int)larger.length() - 1;
                int j = (int)smaller.length() - 1;

                while (i >= 0) {
                    int digit1 = larger[i] - '0' - borrow;
                    int digit2 = (j >= 0) ? smaller[j] - '0' : 0;

                    borrow = 0;

                    if (digit1 < digit2) {
                        digit1 += 10;
                        borrow = 1;
                    }

                    result = char(digit1 - digit2 + '0') + result;

                    i--;
                    j--;
                }

                number = result;
            }
        }

        removeLeadingZeros();

        return *this;
    }

    // Subtraction assignment operator (x -= y)
    BigInt& operator-=(const BigInt& other) {
        BigInt temp = -other;
        *this += temp;
        return *this;
    }

    // Multiplication assignment operator (x *= y)
    BigInt& operator*=(const BigInt& other) {
        if (number == "0" || other.number == "0") {
            number = "0";
            isNegative = false;
            return *this;
        }

        bool sign = (isNegative != other.isNegative);

        int n = (int)number.length();
        int m = (int)other.number.length();

        string result(n + m, '0');

        for (int i = n - 1; i >= 0; i--) {
            int carry = 0;

            for (int j = m - 1; j >= 0; j--) {
                int digit1 = number[i] - '0';
                int digit2 = other.number[j] - '0';

                int sum = digit1 * digit2
                        + (result[i + j + 1] - '0')
                        + carry;

                result[i + j + 1] = (sum % 10) + '0';
                carry = sum / 10;
            }

            result[i] = carry + '0';
        }

        number = result;
        isNegative = sign;

        removeLeadingZeros();

        return *this;
    }

    // Division assignment operator (x /= y)
    BigInt& operator/=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Division by zero");
        }

        string divisor = other.number;
        bool sign = (isNegative != other.isNegative);

        string q, r;
        divideStrings(number, divisor, q, r);

        number = q;
        isNegative = sign;
        removeLeadingZeros();
        return *this;
    }

    // Modulus assignment operator (x %= y)
    BigInt& operator%=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Modulus by zero");
        }

        string divisor = other.number;

        string q, r;
        divideStrings(number, divisor, q, r);

        number = r;
        removeLeadingZeros();
        return *this;
    }

    // Pre-increment operator (++x)
    BigInt& operator++() {
        *this += BigInt(1);
        return *this;
    }

    // Post-increment operator (x++)
    BigInt operator++(int) {
        BigInt temp;
        temp = *this;
        ++*this;
        return temp;
    }

    // Pre-decrement operator (--x)
    BigInt& operator--() {
        *this -= BigInt(1);
        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp;
        temp = *this;
        --*this;
        return temp;
    }

    // Convert BigInt to string representation
    string toString() const {
        if (isNegative && number != "0")
            return "-" + number;
        else
            return number;
    }

    // Output stream operator (for printing)
    friend ostream& operator<<(ostream& os, const BigInt& num) {
        if (num.isNegative && num.number != "0")
            os << "-" << num.number;
        else
            os << num.number;
        return os;
    }

    // Input stream operator (for reading from input)
    friend istream& operator>>(istream& is, BigInt& num) {
        string inputStr;
        is >> inputStr;
        BigInt temp(inputStr);
        num = temp;
        return is;
    }

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
};

// Binary addition operator (x + y)
BigInt operator+(BigInt lhs, const BigInt& rhs) {
    BigInt result = lhs;
    result += rhs;
    return result;
}

// Binary subtraction operator (x - y)
BigInt operator-(BigInt lhs, const BigInt& rhs) {
    BigInt result = lhs;
    result -= rhs;
    return result;
}

// Binary multiplication operator (x * y)
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    BigInt result = lhs;
    result *= rhs;
    return result;
}

// Binary division operator (x / y)
BigInt operator/(BigInt lhs, const BigInt& rhs) {
    BigInt result = lhs;
    result /= rhs;
    return result;
}

// Binary modulus operator (x % y)
BigInt operator%(BigInt lhs, const BigInt& rhs) {
    BigInt result = lhs;
    result %= rhs;
    return result;
}

// Equality comparison operator (x == y)
bool operator==(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.isNegative != rhs.isNegative) return false;
    return lhs.number == rhs.number;
}

// Inequality comparison operator (x != y)
bool operator!=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs == rhs);
}

// Less-than comparison operator (x < y)
bool operator<(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.isNegative && !rhs.isNegative)
        return true;
    else if (!lhs.isNegative && rhs.isNegative)
        return false;
    else if (lhs.isNegative && rhs.isNegative) {
        if (lhs.compareMagnitude(rhs) == 1)
            return true;
        else
            return false;
    }
    else {
        if (lhs.compareMagnitude(rhs) == -1)
            return true;
        else
            return false;
    }
}

// Less-than-or-equal comparison operator (x <= y)
bool operator<=(const BigInt& lhs, const BigInt& rhs) {
    return (lhs < rhs) || (lhs == rhs);
}

// Greater-than comparison operator (x > y)
bool operator>(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs <= rhs);
}

// Greater-than-or-equal comparison operator (x >= y)
bool operator>=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs < rhs);
}

int main() {
    cout << "=== BigInt Class Test Program ===" << endl << endl;

    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;
    BigInt a(12345);              // Should create BigInt from integer
    BigInt b("-67890");           // Should create BigInt from string
    BigInt c("0");                // Should handle zero correctly
    BigInt d = a;                 // Should use copy constructor
    cout << "a (from int): " << a << endl;        // Should print "12345"
    cout << "b (from string): " << b << endl;     // Should print "-67890"
    cout << "c (zero): " << c << endl;            // Should print "0"
    cout << "d (copy of a): " << d << endl << endl; // Should print "12345"

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;
    cout << "a + b = " << a + b << endl;          // Should calculate 12345 + (-67890)
    cout << "a - b = " << a - b << endl;          // Should calculate 12345 - (-67890)
    cout << "a * b = " << a * b << endl;          // Should calculate 12345 * (-67890)
    cout << "b / a = " << b / a << endl;          // Should calculate (-67890) / 12345
    cout << "a % 100 = " << a % BigInt(100) << endl << endl; // Should calculate 12345 % 100

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;
    cout << "a == d: " << (a == d) << endl;       // Should be true (12345 == 12345)
    cout << "a != b: " << (a != b) << endl;       // Should be true (12345 != -67890)
    cout << "a < b: " << (a < b) << endl;         // Should be false (12345 < -67890)
    cout << "a > b: " << (a > b) << endl;         // Should be true (12345 > -67890)
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl; // Should be true (0 == 0)

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;
    cout << "-a: " << -a << endl;                 // Should print "-12345"
    cout << "++a: " << ++a << endl;               // Should increment and print "12346"
    cout << "a--: " << a-- << endl;               // Should print "12346" then decrement
    cout << "a after decrement: " << a << endl << endl; // Should print "12345"

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;
    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");
    cout << "Very large addition: " << num1 + num2 << endl;
    cout << "Very large multiplication: " << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;
    BigInt zero(0);
    BigInt one(1);
    try {
        BigInt result = one / zero;               // Should throw division by zero error
        cout << "Division by zero succeeded (unexpected)" << endl;
    } catch (const runtime_error& e) {
        cout << "Division by zero correctly threw error: " << e.what() << endl;
    }
    cout << "Multiplication by zero: " << one * zero << endl;        // Should be "0"
    cout << "Negative multiplication: " << BigInt(-5) * BigInt(3) << endl;  // Should be "-15"
    cout << "Negative division: " << BigInt(-10) / BigInt(3) << endl;       // Should be "-3"
    cout << "Negative modulus: " << BigInt(-10) % BigInt(3) << endl;        // Should be "-1"

    return 0;
}
