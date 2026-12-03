// Advent of Code 2026 - Day 1
// Find the three most frequent IDs in the input and multiply them together.
// Find the three least frequent IDs in the input and multiply them together.

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <vector>

struct IdCount
{
	int id;
	int count;
};

void multiplyExtremeThree(std::vector<IdCount> idCounts, auto comp)
{
	if (idCounts.size() < 3)
	{
		std::cerr << "Not enough unique IDs to find the extreme three." << '\n';
		return;
	}

	std::ranges::sort(idCounts, comp, &IdCount::count);

	int first = idCounts[0].id;
	int second = idCounts[1].id;
	int third = idCounts[2].id;

	int product = first * second * third;
	std::cout << first << ", " << second << ", and " << third << '\n' << "Product: " << product << '\n';
}

int main()
{
	std::ifstream file("puzzle_input.txt");
	if (!file)
	{
		std::cerr << "Error opening file." << std::endl;
		return 1;
	}

	std::unordered_map<int, int> numberCounts;

	int number;

	while (file >> number)
	{
		++numberCounts[number];
	}

	// move the counts into a container that can be sorted
	std::vector<IdCount> idCounts;
	for (const auto& [id, count] : numberCounts)
	{
		idCounts.push_back({ id, count });
	}

	std::cout << "\nThe three most frequent IDs are: ";
	multiplyExtremeThree(idCounts, std::ranges::greater{});

	std::cout << "\nThe three least frequent IDs are: ";
	multiplyExtremeThree(idCounts, std::ranges::less{});

	return 0;
}