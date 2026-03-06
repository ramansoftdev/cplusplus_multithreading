#include <iostream>
#include <vector>
#include <thread>
#include <mutex>

class Counter {

private :
	int count = 0;
	std::mutex mtx;
public :
	void increment() {
		std::scoped_lock lock(mtx);
		count++;
	}

	int get() { return count; }
};



int learnscopedlock() {

	Counter c;

	std::vector<std::thread> threads{};

	for(int i = 0; i < 10; i++) {
		threads.emplace_back([&c]() {
			for (int j =0 ; j <100; j++)
			c.increment();
			});
	}

	for (auto& t : threads) {
		t.join();
	}

	std::cout << "Final count is" << c.get() << std::endl;


	return 0;
}