export module day1;
import std;
import day;

export class day1_solver : public day_solver {
public:
	constexpr int day_number() const override { return 1; }
	std::string solve_part1() override;
	std::string solve_part2() override;
	day1_solver() = default;
};