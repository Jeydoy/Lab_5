// Lysenko Yevhenii K-27
// Variant 22
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <future>
#include <syncstream>

void Process(const std::string& Name, int DurationSec) {
	std::this_thread::sleep_for(std::chrono::seconds(DurationSec));
	std::osyncstream(std::cout) << Name << " \n";
}

void Slow(const std::string& Name) {
	Process(Name, 7);
}

void Fast(const std::string& Name) {
	Process(Name, 1);
}

void Work() {
	auto Start = std::chrono::high_resolution_clock::now();
	std::osyncstream(std::cout) << "Work started\n";
	
	auto SideThread = std::async(std::launch::async, []() {
		Slow("C2");
		Fast("D2");
		});
	Fast("A");
	Slow("B");
	Fast("C1");
	
	SideThread.get();

	Fast("D1");
	Fast("F");

	auto End = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> Elapsed = End - Start;
	std::osyncstream(std::cout) << "Work is done! Total time: "<< Elapsed.count()<<" seconds.\n";
}

int main() {
	Work();
	return 0;
}