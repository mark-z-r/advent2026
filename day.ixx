export module day;
import std;

export class day_solver {
public:
	virtual constexpr int day_number() const = 0;
	virtual std::string solve_part1() = 0;
	virtual std::string solve_part2() = 0;
};

export constexpr char const colors[] = { 'r', 'o', 'y', 'g', 'b', 'v' };