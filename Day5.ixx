export module day5;
import day;
import std;

export class day5_solver : public day_solver {
public:
	constexpr int day_number() const override { return 5; }
	std::string solve_part1()  override {
		std::unordered_set<int> results;
		for (int i = 0; i < buttons.size(); ++i) {
			int input = 0;
			input = buttons[i]->press(input);
			results.insert(input);
			for (int j = 0; j < buttons.size(); ++j) {
				input = 0;
				input = buttons[i]->press(input);
				input = buttons[j]->press(input);
				results.insert(input);
				for (int k = 0; k < buttons.size(); ++k) {
					input = 0;
					input = buttons[i]->press(input);
					input = buttons[j]->press(input);
					input = buttons[k]->press(input);
					results.insert(input);
				}
			}
		}
		return std::to_string(std::reduce(results.begin(), results.end(), 0, std::plus<int>()));
	}


	std::string solve_part2() override {
		bool reachable[10000] = { false };
		reachable[0] = true; 
		int total = 0;
		bool changed = true;
		while (changed) {
			changed = false;
			for (int n = 0; n < sizeof(reachable) / sizeof(reachable[0]); ++n) {
				for (int i = 0; i < buttons.size(); ++i) {
					if (reachable[n]) {
						int new_value = buttons[i]->press(n);
						if (new_value >= 0 && new_value < 10000 && !reachable[new_value]) {
							reachable[new_value] = true;
							changed = true;
						}
					}
				}
			}
		}
		for (int n = 0; n < sizeof(reachable) / sizeof(reachable[0]); ++n) {
			if (reachable[n]) {
				total += n;
			}
		}
		return std::to_string(total);
	}

	day5_solver() {
		std::ifstream input_file("dat/day5_input.txt");
		std::string button_text;
		int i = 0;
		while (std::getline(input_file, button_text, ' ')) {
			if (button_text == "[bksp]") {
				buttons.push_back(new backspace_button());
			}
			else if (button_text.contains("->")) {
				int pattern = button_text[1] - '0';
				int replacement = button_text[4] - '0';
				buttons.push_back(new replace_button(pattern, replacement));
			}
			else if (button_text.starts_with("[/")) {
				int value = button_text[2] - '0';
				buttons.push_back(new divide_button(value));
			}
			else if (button_text.starts_with("[*")) {
				int value = button_text[2] - '0';
				buttons.push_back(new multiply_button(value));
			}
			else if (button_text == "[oct]") {
				buttons.push_back(new octal_button());
			}
			else if (button_text.starts_with("[")) {
				int value = button_text[1] - '0';
				buttons.push_back(new append_button(value));
			}
		}
	}
private:
	static std::vector<int> as_digits(int value) {
		std::vector<int> digits;
		do {
			digits.push_back(value % 10);
			value /= 10;
		} while (value > 0);
		std::reverse(digits.begin(), digits.end());
		return digits;
	}
	class button {
	public:
		virtual int press(int input) = 0;
	};
	class backspace_button : public button {
	public:
		int press(int input) override {
			return input / 10;
		}

	};
	class replace_button : public button {
	public:
		int pattern;
		int replacement;
		replace_button(int pattern, int replacement) : pattern(pattern), replacement(replacement) {}
		int press(int input) override {
			int value = 0;
			for (int digit : as_digits(input)) {
				if (digit == pattern) {
					value = value * 10 + replacement;
				}
				else {
					value = value * 10 + digit;
				}
			}
			return value;
		}
	};
	class append_button : public button {
	public:
		int value;
		append_button(int value) : value(value) {}
		int press(int input) override {
			return input * 10 + value;
		}
	};
	class multiply_button : public button {
	public:
		int value;
		multiply_button(int value) : value(value) {}
		int press(int input) override {
			return input * value;
		}
	};
	class divide_button : public button {
	public:
		int value;
		divide_button(int value) : value(value) {}
		int press(int input) override {
			return input / value;
		}
	};
	class octal_button : public button {
	public:
		int press(int input) override {
			int value = 0;
			int power = 1;
			while (input > 0) {
				value += (input % 8) * power;
				input /= 8;
				power *= 10;
			};
			return value;
		}
	};
	std::vector<button*> buttons;
};