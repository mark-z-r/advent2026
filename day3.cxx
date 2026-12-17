module day3;
import std;



day3_solver::day3_solver()
{
	std::ifstream input_file("dat/day3_input.txt");
	std::string line;
	while (std::getline(input_file, line)) {
		decltype(input)::value_type row; // good practice? IDK, but i learned stuff
		for (char c : line) {
			row.push_back(c == '#');
		}
		input.push_back(row);
	}
}

std::string day3_solver::solve_part1()
{
	int total_squares = 0;
	for (size_t i = 0; i < input.size() - 1; ++i) {
		for (size_t j = 0; j < input[i].size() - 1; ++j) {
			if (input[i][j]) {
				size_t max_side_length = std::min(input.size() - i, input[i].size() - j) - 1;
				for (size_t side_length = 1; side_length <= max_side_length; ++side_length) {
					if (input[i + side_length][j] && input[i][j + side_length] && input[i + side_length][j + side_length]) {
						total_squares++;
					}
				}
			}

		}
	}
	return std::to_string(total_squares);
}

std::string day3_solver::solve_part2()
{
	int total_squares = 0;
	for (size_t i = 0; i < input.size() - 1; ++i) {
		for (size_t j = 0; j < input[i].size() - 1; ++j) {
			size_t max_side_length = std::min(input.size() - i, input[i].size() - j) - 1;
			for (size_t side_length = 1; side_length <= max_side_length; ++side_length) {
				for (size_t rotation = 0; rotation < side_length; ++rotation) {
					if (input[i+rotation][j] &&
						input[i + side_length][j+rotation] &&
						input[i + side_length - rotation][j + side_length] &&
						input[i][j + side_length - rotation]) {
						++total_squares;
					}
				}
			}

		}
	}
	return std::to_string(total_squares);
}