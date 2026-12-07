/*Holy digits Batman! The Riddler is planning his next caper somewhere on
Pennsylvania Avenue. in his usual sporting fashion, he has left the address in
the form of a puzzle. The address on Pennsylvania is a four-digit number
where:

• All four digits are different

• The digit in the thousands place is three times the digit in the tens place

• The number is odd

• The sum of the digits is 27

Write a program that uses a loop (or loops) to find the address where the
riddler plans to strike.*/
#include <iostream>
using namespace std;

int main() {
    for (int i = 1000; i <= 9999; i++) {
        int r  = i % 10;          // ones place
        int r2 = (i / 10) % 10;   // tens place
        int r3 = (i / 100) % 10;  // hundreds place
        int r4 = i / 1000;        // thousands place

        int sum = r + r2 + r3 + r4;

        bool allDifferent = (r != r2 && r != r3 && r != r4 &&
                             r2 != r3 && r2 != r4 &&
                             r3 != r4);

        if (allDifferent && (r4 == 3 * r2) && (i % 2 != 0) && (sum == 27)) {
            cout << "The address is: " << i << endl;
            return 0;
        }
    }

    cout << "Address not found." << endl;
    return 0;
}