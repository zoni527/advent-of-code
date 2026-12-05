#include <fstream>
#include <iostream>
#include <string>

int main()
{
	std::ifstream	input("./04_input.txt");

	if (!input) {
		std::cerr << "Couldn't open input file\n";
		return 1;
	}

	std::string	line;
	std::string	barcode;

	while (std::getline(input, line))
		barcode += line;

	size_t	period = 1;

	for (; period < barcode.length(); ++period) {
		std::string	subset = barcode.substr(0, period);
		bool		conflict = false;

		for (size_t i = period; i < barcode.length(); ++i) {
			char&	target = subset[i % period];
			char	source = barcode[i];

			if (target == '?') {
				target = source;
				continue;
			}
			if (source != '?' && target != source) {
				conflict = true;
				break;
			}
		}
		if (!conflict)
			break;
	}
	std::cout << "Period: " << period << "\n";
	std::cout << "Total instructions: " << period << "\n";

	return 0;
}
