module day7;
import std; 

day7_solver::day7_solver() {
	std::ifstream input_file("dat/day7_input.txt");
	std::regex between_regex(R"((\w+) is between (\w+) and (\w+))");
	std::regex at_regex(R"((\w+) is at (\d+),(\d+))");
	std::regex offset_regex(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
	for (std::string line; std::getline(input_file, line);) {
		if (line.contains("between")) {
			std::smatch match;
			if (std::regex_match(line, match, between_regex)) {
				location_constraint constraint;
				constraint.type = constraint_type::BEETWEEN;
				constraint.data = midpoint_position{ match[2], match[3] };
				locations.emplace(match[1], constraint);
			}
		}
		else if (line.contains("at")) {
			std::smatch match;
			if (std::regex_match(line, match, at_regex)) {;
				location_constraint constraint;
				constraint.type = constraint_type::AT;
				constraint.data = absolute_position{ std::stoi(match[2]), std::stoi(match[3]) };
				locations.emplace(match[1], constraint);
			}
		}
		else if (line.contains("from")) {
			std::smatch match;
			if (std::regex_match(line, match, offset_regex)) {
				location_constraint constraint;
				constraint.type = constraint_type::OFFSET;
				constraint.data = relative_position{ std::stoi(match[2]), std::stoi(match[3]), match[4] };
				locations.emplace(match[1], constraint);
			}
		}
	}
}

day7_solver::absolute_position day7_solver::get_location(const location_name& loc) {
	const auto& constraint = locations.at(loc);
	switch (constraint.type) {
	case constraint_type::AT: {
		return std::get<absolute_position>(constraint.data);
	}
	case constraint_type::OFFSET: {
		const auto& pos = std::get<relative_position>(constraint.data);
		auto base_pos = get_location(pos.loc);
		return absolute_position{ base_pos.x + pos.x, base_pos.y + pos.y };
	}
	case constraint_type::BEETWEEN: {
		const auto& pos = std::get<midpoint_position>(constraint.data);
		auto pos1 = get_location(pos.loc1);
		auto pos2 = get_location(pos.loc2);
		return absolute_position{ (pos1.x + pos2.x) / 2, (pos1.y + pos2.y) / 2 };
	}
	default:
		throw std::runtime_error("Unknown constraint type");
	}
}
std::string day7_solver::solve_part1() {
	absolute_position pos = get_location("SHOVEL");
	return std::format("{}, {}", pos.x, pos.y);
}
std::string day7_solver::solve_part2() {
	return "Not implemented";
}