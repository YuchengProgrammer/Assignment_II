#include <iostream>
using namespace std;

int main() {
    // Q1: How many test cases are there?
    // Q2: What variable should be used to store the total premium?
    int n;
    long long total;
    cin >> n;

    // Q3: How do we process each test case?
    for (int i = 0; i < n; i++) {
        // Q4: How many farmers are in this test case?
        int f;
        cin >> f;

        // Q5: What should the total be initialized to?
        total = 0;

        // Q6: How do we read each farmer's size, animals, and environment value?
        for (int j = 0; j < f; j++) {
            long long size, animals, env;
            cin >> size >> animals >> env;

            // Q7: What is the simplified formula for the premium of one farmer?
            total += size * env;
        }

        // Q8: What should be printed after each test case?
        cout << total << endl;
    }

    // Q9: What value should the program return on success?
    return 0;
}
