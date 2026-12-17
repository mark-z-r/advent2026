module day4;
import std;
import day;

day4_solver::day4_solver() {
	std::ifstream input_file("dat/day4_input.txt");
	std::string barcode;
	while (std::getline(input_file, barcode)) {
		std::vector<char> barcode_vector(barcode.begin(), barcode.end());
		barcodes.push_back(barcode_vector);
	}
	input_file.close();
}


bool matches_barcode(const std::vector<char>& instructions, const std::vector<char>& barcode) {
	for (int i = 0; i < barcode.size(); ++i) {
		if (instructions[i % instructions.size()] != barcode[i] && barcode[i] != '?') {
			return false;
		}
	}
	return true;
}

std::string day4_solver::solve_part1() {
	return "Skipped"; // slow brute force solution, but it works for the small input size
	int total_instructions = 0;
	for (std::vector<char> barcode : barcodes) {
		std::vector<char> instructions{};
		for (int length = 1; length <= barcode.size(); ++length) {
			instructions.assign(length, colors[0]);
			for (size_t x = 0; x < std::pow(6, length); ++x) {
				for (size_t i = 0; i < length; ++i) {
					instructions[i] = colors[(x / static_cast<int>(std::pow(6, i))) % 6];
				}
					if (matches_barcode(instructions, barcode)) {
						total_instructions += length;
						goto next_barcode;
					}

			}
		}
		next_barcode:
	}
	return std::to_string(total_instructions);
}

std::string day4_solver::solve_part2() {
	std::vector<char> barcode;
	for (std::vector<char> partial_barcode : barcodes) {
		barcode.append_range(partial_barcode);
	}
	std::vector<char> instructions{};
	for (int length = 1; length <= barcode.size(); ++length) {
		instructions.assign(std::begin(barcode), std::begin(barcode) + length);
		for (int cycle = 0; cycle + length <= barcode.size(); cycle += length) {
			for (int i = 0; i < length; ++i) {
				if (barcode[cycle + i] != instructions[i] && barcode[cycle + i] != '?') {
					if (instructions[i] == '?') {
						instructions[i] = barcode[cycle + i];
					} else {
						goto next_length;
					}
				}
			}
		} // if we get here, we have a match
		return std::to_string(length); // early return, since we are looking for the shortest length
		next_length:
	}
	return "Error"; // should never happen
}