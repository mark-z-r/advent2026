export module day2;
import day;

export class day2_solver : public day_solver {
public:
	constexpr int day_number() const override { return 2; }
	std::string solve_part1() override;
	std::string solve_part2() override;
};