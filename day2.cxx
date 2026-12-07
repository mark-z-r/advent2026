module day2;
import std;

namespace day2 {
	static constexpr int index_of(char c) {
		switch (c) {
		case 'r':
			return 0;
		case 'o':
			return 1;
		case 'y':
			return 2;
		case 'g':
			return 3;
		case 'b':
			return 4;
		case 'v':
			return 5;
		default:
			return -1;
		}
	}
	int solve_part1() {
		std::ifstream input_file("dat/day2_input.txt");
		int previous_index = 0;
		int total_distance = 0;
		for (char c : std::ranges::istream_view<char>(input_file)) {
			int current_index = index_of(c);
			int distance = (current_index - previous_index + 6) % 6;
			if (distance == 0) {
				distance = 6;
			}
			total_distance += distance;
			previous_index = current_index;
		}
		return total_distance;
	}
	constexpr const char colors[] = { 'r', 'o', 'y', 'g', 'b', 'v' };

	int solve_part2() {
		std::ifstream input_file("dat/day2_input.txt");
		int counts[] = { 1, 0, 0, 0, 0, 0 }; // start with 1 red, 0 orange, 0 yellow, 0 green, 0 blue, 0 violet
		for (char c : std::ranges::istream_view<char>(input_file)) {
			++counts[index_of(c)];
		}
		int max_distance = 0;
		for (int count : counts) {
			if (count >= 2) {
				max_distance += (count - 1) * 6;
			}
		}
		int i = 0;
		for (;;) {
			if (counts[i]) {
				int next = (i + 5) % 6;
				for (; next != i && counts[next] == 0; next = (next + 5) % 6) {};
				if (next == i) {
					break;
				}
				if (next < i) {
					max_distance += next - i + 6;
				}
				else {
					max_distance += next - i;
				}
				counts[i] = 0;
				i = next;
			}
			else {
				++i;
			}

		}
		return max_distance;
	}
}