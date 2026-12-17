// advent2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

import std;
import day1;
import day2;
import day3;
import day4;
import day5;
import day6;
import day7;
import day;

void print_solutions(day_solver* const day) {
	std::print("Day {} Solution Part 1: {}\n", day->day_number(), day->solve_part1());
	std::print("Day {} Solution Part 2: {}\n", day->day_number(), day->solve_part2());
}

int main()
{
	std::print("Hello Advent of Code 2026!\n");
	day_solver* const days[] = { new day1_solver(), new day2_solver(), new day3_solver(), new day4_solver(), new day5_solver(), new day6_solver(), new day7_solver() };
	for (day_solver* const day : days) {
		print_solutions(day);
	}
	return 0;
}