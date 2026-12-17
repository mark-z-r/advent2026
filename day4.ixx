export module day4;
import day;
import std;

export class day4_solver : public day_solver {
public:
	constexpr int day_number() const override { return 4; }

	std::string solve_part1() override;
	std::string solve_part2() override;
	day4_solver();
private:
	size_t required_instruction_count(const std::span<const char> barcode);
	std::vector<std::vector<char>> barcodes;
};