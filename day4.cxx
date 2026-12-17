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

size_t day4_solver::required_instruction_count(const std::span<const char> barcode) {
	std::vector<char> instructions{};
	for (size_t length = 1; length < barcode.size(); ++length) {
		instructions.assign(std::begin(barcode), std::begin(barcode) + length);
		for (size_t cycle = 0; cycle < barcode.size(); cycle += length) {
			for (size_t i = 0; i < std::min(length, barcode.size() - cycle); ++i) {
				if (barcode[cycle + i] != instructions[i] && barcode[cycle + i] != '?') {
					if (instructions[i] == '?') {
						instructions[i] = barcode[cycle + i];
					} else {
						goto next_length;
					}
				}
			}
		} // if we get here, we have a match
		return length;
		next_length:
	}
	return barcode.size(); // A barcode of length N can always be matched by a instruction set of length N
}
std::string day4_solver::solve_part1() {
	size_t total_length = 0;
	for (auto& barcode : barcodes) {
		total_length += required_instruction_count(barcode);
	}
	return std::to_string(total_length);
}

std::string day4_solver::solve_part2() {
	std::vector<char> barcode;
	for (const std::vector<char>& partial_barcode : barcodes) {
		barcode.append_range(partial_barcode);
	}
	return std::to_string(required_instruction_count(barcode));
}