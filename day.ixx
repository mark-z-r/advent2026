export module day;

export class day_solver {
public:
	const int day_number;
	virtual int solve_part1() = 0;
	virtual int solve_part2() = 0;
};