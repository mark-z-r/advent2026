module day1;
import std;
namespace views = std::ranges::views;

	typedef short container_id;
	std::string day1_solver::solve_part1() {
		std::ifstream input_file("dat/day1_input.txt");
		std::array<int, 1000> counts{};
		std::array<container_id, 3> leaderboard{ 0,0,0 };
		counts.fill(0);
		for (container_id x : std::ranges::istream_view<container_id>(input_file)) {
			++counts[x];
		}
		for (container_id i = 0; i < 1000; ++i) {
			if (counts[i] > counts[leaderboard[0]]) {
				leaderboard[2] = leaderboard[1];
				leaderboard[1] = leaderboard[0];
				leaderboard[0] = i;
			}
			else if (counts[i] > counts[leaderboard[1]]) {
				leaderboard[2] = leaderboard[1];
				leaderboard[1] = i;
			}
			else if (counts[i] > counts[leaderboard[2]]) {
				leaderboard[2] = i;
			}

		}
		return std::to_string(leaderboard[0] * leaderboard[1] * leaderboard[2]);
	}
	std::string day1_solver::solve_part2() {
		std::ifstream input_file("dat/day1_input.txt");
		std::array<int, 1000> counts{};
		std::array<container_id, 3> leaderboard{ -1,-1,-1 };
		counts.fill(0);
		for (container_id x : std::ranges::istream_view<container_id>(input_file)) {
			++counts[x];
		}
		for (container_id i = 0; i < 1000; ++i) {
			if (counts[i] == 0) {
				continue;
			}
			if (leaderboard[0] == -1 || counts[i] < counts[leaderboard[0]]) {
				leaderboard[2] = leaderboard[1];
				leaderboard[1] = leaderboard[0];
				leaderboard[0] = i;
			}
			else if (leaderboard[1] == -1 || counts[i] < counts[leaderboard[1]]) {
				leaderboard[2] = leaderboard[1];
				leaderboard[1] = i;
			}
			else if (leaderboard[2] == -1 || counts[i] < counts[leaderboard[2]]) {
				leaderboard[2] = i;
			}

		}
		return std::to_string(leaderboard[0] * leaderboard[1] * leaderboard[2]);
	}
