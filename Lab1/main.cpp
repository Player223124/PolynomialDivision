#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

void normalize(vector<float>& poly) {
	while ((size(poly) != 0) && (poly[size(poly) - 1] == 0)) poly.pop_back();
	if (size(poly) == 0) poly.push_back(0);
}

void polydiv(vector<float>& remainder, vector<float>& divider, vector<float>& quot) {
	normalize(remainder);
	normalize(divider);

	float shift_len = 0;

	if (size(remainder) >= size(divider)) {
		shift_len = size(remainder) - size(divider);
		vector<float> add;
		for (short i = 0; i < shift_len; i++) {
			divider.insert(divider.begin(), 0);
		}
	}

	float currentDivider = divider[size(divider) - 1];
	
	for (short i = 0; i <= shift_len; i++) {
		float mult = remainder.back() / currentDivider;
		quot.insert(quot.begin(), mult);

		if (mult != 0) {
			std::vector<float> d;
			for (float u : divider) {
				d.push_back(mult * u);
			}
			for (size_t j = 0; j < remainder.size(); ++j) {
				remainder[j] = remainder[j] - d[j];
			}
		}

		remainder.pop_back();
		divider.erase(divider.begin());
	}
	
	normalize(remainder);
}

string visualize(vector<float> poly) {
	string answer = "";
	for (short i = size(poly) -1; i >= 0; i--) {
		if (poly[i] == 0);
		else if (i == size(poly) - 1 && poly[i] > 0) answer += to_string(poly[i]).substr(0, 5) + " * x^" + to_string(i);
		else if (poly[i] > 0) answer += " + " + to_string(poly[i]).substr(0, 5) + " * x^" + to_string(i);
		else if (poly[i] < 0) answer += " " + to_string(poly[i]).substr(0, 5) + " * x^" + to_string(i);
	}
	return answer;
}

int main() {
	setlocale(LC_ALL, "RUS");
	vector<float> remainder = { 12, -2, 12, -2, -5, 1 };
	vector<float> divider = { 17, -3, -5, 1 };
	vector<float> quot;
	cout << "(" << visualize(remainder) << ") = (" << visualize(divider) << ") * (";
	polydiv(remainder, divider, quot);
	cout << visualize(quot) << ") + (" << visualize(remainder) << ") ";

}