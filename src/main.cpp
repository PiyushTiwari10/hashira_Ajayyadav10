#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>


#include <boost/multiprecision/cpp_int.hpp>
#include <boost/rational.hpp>


#include "json.hpp" // nlohmann single-header


using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;
using std::endl;


using boost::multiprecision::cpp_int;
using Rational = boost::rational<cpp_int>;


struct Point {
cpp_int x;
cpp_int y;
};


int digitVal(char c) {
if (c >= '0' && c <= '9') return c - '0';
if (c >= 'a' && c <= 'z') return 10 + (c - 'a');
if (c >= 'A' && c <= 'Z') return 10 + (c - 'A');
return -1;
}


cpp_int parseInBase(const string &s, int base) {
cpp_int val = 0;
for (char ch : s) {
int d = digitVal(ch);
if (d < 0 || d >= base) {
throw std::runtime_error("Invalid digit for base " + std::to_string(base));
}
val *= base;
val += d;
}
return val;
}


Rational lagrange_P0(const vector<Point> &pts, int k) {
// P(0) = Σ y_i * Π_{j≠i} (-x_j) / (x_i - x_j)
Rational result(0);
for (int i = 0; i < k; ++i) {
Rational term(pts[i].y); // y_i / 1
for (int j = 0; j < k; ++j) {
if (i == j) continue;
cpp_int num = -pts[j].x; // -x_j
cpp_int den = (pts[i].x - pts[j].x); // x_i - x_j
term *= Rational(num, den);
}
result += term;
}
return result; // exact rational
}


int main(int argc, char **argv) {
if (argc < 2) {
std::cerr << "Usage: ./secret <input.json>\n";
return 1;
}


const string path = argv[1];


// Read JSON file
std::ifstream fin(path);
if (!fin) {
std::cerr << "Cannot open input file: " << path << "\n";
return 1;
}

json j;
fin >> j;
fin.close();

// Extract n and k
int n = j["keys"]["n"];
int k = j["keys"]["k"];

cout << "n = " << n << ", k = " << k << endl;

// Parse points
vector<Point> points;
for (auto& [key, val] : j.items()) {
if (key == "keys") continue;

int x = std::stoi(key);
int base = std::stoi(val["base"].get<string>());
string value = val["value"].get<string>();

cpp_int y = parseInBase(value, base);
points.push_back({cpp_int(x), y});

cout << "Point (" << x << ", " << y << ")" << endl;
}

// Sort points by x-coordinate for consistency
std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
return a.x < b.x;
});

// Take the first k points for interpolation
if ((int)points.size() >= k) {
vector<Point> selectedPoints(points.begin(), points.begin() + k);

// Calculate the constant term (secret) using Lagrange interpolation
Rational secret = lagrange_P0(selectedPoints, k);

cout << "The secret (constant term) is: " << secret << endl;
} else {
std::cerr << "Not enough points for interpolation. Need " << k << ", have " << points.size() << endl;
return 1;
}

return 0;
}