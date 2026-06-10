#include <print>
#include <vector>
#include <random>
#include "skew_heap.hpp"

int main()
{
	std::random_device rd;
	std::uniform_int_distribution<int> dist(0, 100);

	std::vector<int> data(10, 0);
	for (int& iRef : data)
		iRef = dist(rd);

	auto lessThan = [](int lArg, int rArg) {return lArg < rArg; };
	auto greaterThan = [](int lArg, int rArg) {return lArg > rArg; };

	skew_heap<int, decltype(lessThan)> minHeap{ lessThan };
	skew_heap<int, decltype(greaterThan)> maxHeap{ greaterThan };

	for (const int value : data)
	{
		if (maxHeap.empty() || (value < maxHeap.top()))
			maxHeap.insert(value);
		else
			minHeap.insert(value);

		if (maxHeap.size() >= minHeap.size() + 2)
		{
			minHeap.insert(maxHeap.top());
			maxHeap.pop();
		}
		else if (minHeap.size() >= maxHeap.size() + 2)
		{
			maxHeap.insert(minHeap.top());
			minHeap.pop();
		}
	}

	const double median = (maxHeap.size() == minHeap.size())
						? (maxHeap.top() + minHeap.top()) / 2.0
						: ((maxHeap.size() > minHeap.size()) ? maxHeap.top() : minHeap.top());

	std::println("Data  : {}", data);
	std::println("Median: {:.2f}", median);
}