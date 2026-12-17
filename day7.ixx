export module day7;
import day;

export class day7_solver : public day_solver {
public:
	constexpr int day_number() const override { return 7; };
	std::string solve_part1() override;
	std::string solve_part2() override;
	day7_solver();
private:
	enum constraint_type {
		AT,
		OFFSET,
		BEETWEEN,
	};
	typedef std::string location_name;
	struct absolute_position {
		int x;
		int y;
	};
	struct relative_position {
		int x;
		int y;
		location_name loc;
	};
	struct midpoint_position {
		location_name loc1;
		location_name loc2;
	};
	typedef std::variant<absolute_position, relative_position, midpoint_position> constraint_data;
	struct location_constraint {
		constraint_type type;
		constraint_data data;
	};
	std::unordered_map<location_name, location_constraint> locations;
	absolute_position get_location(const location_name& loc);
};