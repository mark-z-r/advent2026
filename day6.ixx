export module day6;
import day;
import std;

export class day6_solver : public day_solver {
public:
	constexpr int day_number() const override { return 6; }
	std::string solve_part1() override;
	std::string solve_part2() override;
	day6_solver();
private:
	void unfold();
	void unfold_first_row();
	std::pair<int, int> get_grid_size();
	std::vector<std::vector<int>> grid;
	std::map<int, std::set<int>> lights;
};