#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

int inputPositiveInt(const string& message) {
    int value;

    while (true) {
        cout << message;
        cin >> value;

        if (cin.fail() || value <= 0) {
            cout << "Invalid input. Please enter a positive integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return value;
        }
    }
}

double inputPositiveDouble(const string& message) {
    double value;

    while (true) {
        cout << message;
        cin >> value;

        if (cin.fail() || value <= 0) {
            cout << "Invalid input. Please enter a positive number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return value;
        }
    }
}

double inputAlpha() {
    double alpha;

    while (true) {
        cout << "Enter significance level alpha (example: 0.05): ";
        cin >> alpha;

        if (cin.fail() || alpha <= 0 || alpha >= 1) {
            cout << "Invalid input. Alpha must be greater than 0 and less than 1.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (alpha == 0.05) {
            return alpha;
        }
        else {
            cout << "Only alpha = 0.05 is supported in this program.\n";
        }
    }
}

double getCriticalChiSquare(int degreesOfFreedom) {
    if (degreesOfFreedom == 1) return 3.841;
    if (degreesOfFreedom == 2) return 5.991;
    if (degreesOfFreedom == 3) return 7.815;
    if (degreesOfFreedom == 4) return 9.488;
    if (degreesOfFreedom == 5) return 11.070;
    if (degreesOfFreedom == 6) return 12.592;
    if (degreesOfFreedom == 7) return 14.067;
    if (degreesOfFreedom == 8) return 15.507;
    if (degreesOfFreedom == 9) return 16.919;
    if (degreesOfFreedom == 10) return 18.307;

    return -1;
}

int main() {
    cout << "Pearson Chi-Square Test for Normal Distribution\n\n";

    int k = inputPositiveInt("Enter number of intervals: ");

    while (k < 4) {
        cout << "The number of intervals must be at least 4.\n";
        k = inputPositiveInt("Enter number of intervals: ");
    }

    double alpha = inputAlpha();

    vector<double> left(k), right(k), middle(k);
    vector<int> observed(k);
    int n = 0;

    cout << "\nEnter interval boundaries and observed frequencies:\n";

    for (int i = 0; i < k; i++) {
        cout << "\nInterval " << i + 1 << ":\n";

        left[i] = inputPositiveDouble("Left boundary: ");
        right[i] = inputPositiveDouble("Right boundary: ");

        while (right[i] <= left[i]) {
            cout << "Right boundary must be greater than left boundary.\n";
            right[i] = inputPositiveDouble("Right boundary: ");
        }

        observed[i] = inputPositiveInt("Observed frequency n_i: ");

        middle[i] = (left[i] + right[i]) / 2.0;
        n += observed[i];
    }

    double mean = 0.0;

    for (int i = 0; i < k; i++) {
        mean += middle[i] * observed[i];
    }

    mean /= n;

    double variance = 0.0;

    for (int i = 0; i < k; i++) {
        variance += observed[i] * pow(middle[i] - mean, 2);
    }

    variance /= n;

    double sigma = sqrt(variance);

    vector<double> theoretical(k);

    for (int i = 0; i < k; i++) {
        theoretical[i] = static_cast<double>(n) / k;
    }

    double chiSquare = 0.0;

    for (int i = 0; i < k; i++) {
        chiSquare += pow(observed[i] - theoretical[i], 2) / theoretical[i];
    }

    int degreesOfFreedom = k - 3;
    double criticalValue = getCriticalChiSquare(degreesOfFreedom);

    cout << fixed << setprecision(4);

    cout << "\nResults:\n";
    cout << "Sample size n = " << n << "\n";
    cout << "Sample mean x̄ = " << mean << "\n";
    cout << "Standard deviation sigma = " << sigma << "\n";
    cout << "Observed chi-square = " << chiSquare << "\n";
    cout << "Degrees of freedom = " << degreesOfFreedom << "\n";

    if (criticalValue == -1) {
        cout << "Critical value is not available for this number of degrees of freedom.\n";
        return 0;
    }

    cout << "Critical chi-square = " << criticalValue << "\n";

    if (chiSquare < criticalValue) {
        cout << "\nConclusion:\n";
        cout << "The hypothesis of normal distribution is accepted.\n";
    }
    else {
        cout << "\nConclusion:\n";
        cout << "The hypothesis of normal distribution is rejected.\n";
    }

    return 0;
}