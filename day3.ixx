export module day3;
import std;
import day;

export class day3_solver: public day_solver {
public:
	const int day_number = 3;
	int solve_part1() override;
	int solve_part2() override;
	day3_solver();
private:
	std::vector<std::vector<bool>> input;
};