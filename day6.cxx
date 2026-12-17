module day6;
import std;


struct coordinate {
	int x;
	int y;
	constexpr coordinate operator+(const coordinate& other) const {
		return { x + other.x, y + other.y };
	}
	constexpr coordinate operator-(const coordinate& other) const {
		return { x - other.x, y - other.y };
	}
	constexpr bool operator==(const coordinate& other) const {
		return x == other.x && y == other.y;
	}
};

template<>
struct std::formatter<coordinate> : std::formatter<std::string> {
	auto format(const coordinate& c, auto& ctx) const{
		return std::formatter<std::string>::format(std::format("({}, {})", c.x, c.y), ctx);
	}
};

day6_solver::day6_solver() {
	std::ifstream input_file("dat/day6_input.txt");
	std::string node_info;
	while (std::getline(input_file, node_info)) {
		int id;
		int connections[4] = { -1, -1, -1, -1 };
#pragma warning(suppress : 4996)
		std::sscanf(node_info.c_str(), "%d-%d,%d,%d,%d", &id, &connections[0], &connections[1], &connections[2], &connections[3]);
		if (lights.contains(id) == false) {
			lights[id] = {};
		}
		for (int i = 0; connections[i] != -1 && i < 4; ++i) {
			if (lights.contains(connections[i]) == false) {
				lights[connections[i]] = {};
			}
			lights[connections[i]].insert(id);
			lights[id].insert(connections[i]);
		}
	}
}


std::string day6_solver::solve_part1() {
	std::map nodes = lights;
	while (true) {
		auto new_nodes(nodes);
		for (auto& [id, connections] : nodes) {
			if (connections.size() < 4) {
				new_nodes.erase(id);
				for (int connection : connections) {
					if (new_nodes.contains(connection)) {
						new_nodes[connection].erase(id);
					}
				}
			}
		}
		nodes = new_nodes;
		if (nodes.size() == 1) {
			return std::to_string(nodes.begin()->first);
		}
		if (nodes.size() == 0) {
			std::print("No solution found\n");
			break;
		}
	}
	return "Error";
}

std::pair<int, int> day6_solver::get_grid_size() {
	return { 45, 45 };
}

// Unfold/Organize the grid 
void day6_solver::unfold() {
	unfold_first_row();
	for (int y = 0;; ++y) {
		grid.emplace_back(std::vector<int>());
		for (int x = 0; x < grid[y].size(); ++x) {
			bool connected = false;
			for (int connection : lights[grid[y][x]]) {
				if (((x <= 0) || connection != grid[y][x - 1]) && (x >= grid[y].size() - 1 || connection != grid[y][x + 1]) && (y <= 0 || connection != grid[y - 1][x])) {
					grid[y + 1].push_back(connection);
					connected = true;
					break;
				}
			}
			if (!connected) {
				return;
			}
		}
	}
}

// Unfold the first row of the grid
void day6_solver::unfold_first_row() {
	// find a corner node (node with 2 connections)
	grid.emplace_back(std::vector<int>());
	int current_node = std::ranges::find_if(lights, [](const auto& pair) { return pair.second.size() == 2; })->first;
	coordinate current_position{ 0, 0 };
	int last_node = -1;
	while (true) { // repeatedly find next edge node (node with 3 connections) and place it in the grid
		grid[0].push_back(current_node);
		for (int connection : lights[current_node]) { // find new edge node
			if (connection != last_node && lights[connection].size() <= 3) {
				last_node = current_node;
				current_node = connection;
				++current_position.x;
				break;
			}
		}
		if (lights[current_node].size() == 2) {
			// reached the corner at the end of the row
			grid[0].push_back(current_node);
			break;
		}

	}
}

std::string day6_solver::solve_part2() {
	unfold();
	std::vector<coordinate> target_coords = { { 47, 30 },{ 29, 59 },{ 56, 35 } }; // find the coordinates of the three nodes in the grid
	std::vector<coordinate> initial_coords(3); // kernel is the coordinates of the three nodes in the grid
	coordinate ans;
	for (int y = 0; y < grid.size(); ++y) {
		for (int x = 0; x < grid[y].size(); ++x) {
			if (grid[y][x] == 1 || grid[y][x] == 2 || grid[y][x] == 3) {
				initial_coords[grid[y][x] - 1] = { x,y };
			}
			if (grid[y][x] == 2026) {
				ans = { x,y };
			}
		}
	}
	coordinate initial_delta = initial_coords[0] - initial_coords[1];
	coordinate target_delta = target_coords[0] - target_coords[1];
	if (std::abs(initial_delta.x) == std::abs(target_delta.y) && std::abs(initial_delta.y) == std::abs(target_delta.x)) {// if the deltas are swapped, we need to swap the axes
		std::swap(initial_delta.x, initial_delta.y);
		std::swap(initial_coords[0].x, initial_coords[0].y);
		std::swap(ans.x, ans.y);
	}
	bool flip_x = (initial_delta.x * target_delta.x < 0); // if signs of x deltas are different, we need to flip the x axis
	bool flip_y = (initial_delta.y * target_delta.y < 0); // if signs of y deltas are different, we need to flip the y axis
	if (flip_x) {
		ans.x = -ans.x;
		initial_coords[0].x = -initial_coords[0].x;
	}
	if (flip_y) {
		ans.y = -ans.y;
		initial_coords[0].y = -initial_coords[0].y;
	}
	ans = ans - initial_coords[0] + target_coords[0];
	return std::format("{}", ans);
}