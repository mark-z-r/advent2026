export module day3;
import std;
import day;

export class day3_solver: public day_solver {
public:
	constexpr int day_number() const override { return 3; }
	std::string solve_part1() override;
	std::string solve_part2() override;
	day3_solver();
private:
	std::vector<std::vector<char>> input;
};