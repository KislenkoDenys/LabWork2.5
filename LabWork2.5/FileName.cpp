#include <iostream>
#include <chrono>
#include <thread>
#include <future>
#include <syncstream>
#include <string>

using namespace std;

void slow(const string name) {
	this_thread::sleep_for(chrono::seconds(7));
	osyncstream(cout) << name << endl;
}

void quick(const string name) {
	this_thread::sleep_for(chrono::seconds(1));
	osyncstream(cout) << name << endl;
}

void work() {
	auto start_time = chrono::steady_clock::now();
	auto a2_future = async(launch::async, []() {
		slow("A2");
		});
	quick("A1");
	quick("C1");
	quick("C2");
	quick("D2");
	a2_future.get();
	slow("B");
	quick("D1");
	auto end_time = chrono::steady_clock::now();
	chrono::duration<double> total = end_time - start_time;
	cout << "Work is done!\n" << "Work time: " << total << " seconds\n";
}

int main() {
	work();
}