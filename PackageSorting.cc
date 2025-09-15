#include <iostream>
using std::cin;
using std::cerr;
using std::cout;
using std::endl;
using std::getline;

#include <sstream>
using std::istringstream;

#include <string>
using std::string;

string sort(double widthInCm, double heightInCm, double lengthInCm, double massInKg) {
  auto volumeInCm3 = widthInCm * heightInCm * lengthInCm;

  // Imaginary packages are rejected.

  // cout << "heightInCm=" << heightInCm
  //      << ", lengthInCm=" << lengthInCm
  //      << ", and massInKg=" << massInKg
  //      << "; volumeInCm3=" << volumeInCm3
  //      << endl;

  if (volumeInCm3 <= 0.0 || massInKg <= 0.0) {
    return "REJECTED";
  }

  auto isPackageTooBulky = volumeInCm3 >= 1000000.0;
  auto isPackageTooHeavy = massInKg >= 20.0;

  // Where should this package go?

  if (isPackageTooBulky && isPackageTooHeavy) {

    // The package is both too bluky and too heavy; reject it.

    return "REJECTED";
  }

  if (isPackageTooBulky || isPackageTooHeavy) {

    // The package is either too bluky or too heavy; it's special.

    return "SPECIAL";
  }
    
  // The package is neither too bulky or too heavy; it's standard.
  return "STANDARD";
}

int main(int argc, char *const argv[]) {
  string line;

  while (!getline(cin, line).eof()) {
    if (line.empty() || line[0] == '#') {
      continue;
    }

    istringstream input(line);
    double widthInCm = 0.0;
    double heightInCm = 0.0;
    double lengthInCm = 0.0;
    double massInKg = 0.0;

    input >> widthInCm;
    if (input.fail()) {
      cerr << "Failed to read widthInCm from '" << line << "'; skipping" << endl;
      continue;
    }

    input >> heightInCm;
    if (input.fail()) {
      cerr << "Failed to read heightInCm from '" << line << "'; skipping" << endl;
      continue;
    }

    input >> lengthInCm;
    if (input.fail()) {
      cerr << "Failed to read lengthInCm from '" << line << "'; skipping" << endl;
      continue;
    }

    input >> massInKg;
    if (input.fail()) {
      cerr << "Failed to read massInKg from '" << line << "'; skipping" << endl;
      continue;
    }

    auto destination = sort(widthInCm, heightInCm, lengthInCm, massInKg);
    cout << "Package with widthInCm=" << widthInCm
	 << ", heightInCm=" << heightInCm
	 << ", lengthInCm=" << lengthInCm
	 << ", and massInKg=" << massInKg
	 << " goes to " << destination
	 << endl;
  }

  return 0;
}
