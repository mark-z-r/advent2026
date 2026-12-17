export module day7;
import day;

export class day7_solver : public day_solver {
public:
	constexpr int day_number() const override { return 7; };
	std::string solve_part1() override;
	std::string solve_part2() override;
};