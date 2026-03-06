#include<iostream>
#include<thread>
#include<mutex>
#include<queue>
#include<condition_variable>
#include<string>
#include<chrono>


std::queue<std::string> box;

std::mutex mtx;
std::condition_variable cv;
int val = 0;


void producer() {

	for (int i = 1; i <= 5; i++) {
		std::scoped_lock lock(mtx);
		box.push("new task" + std::to_string(i));
		std::cout << box.back() << std::endl;
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}

	cv.notify_one();
}

void consumer() {
	while (true) {
		std::unique_lock lock(mtx);
		cv.wait(lock, []() {return !box.empty(); });
		std::cout << "processing" << box.front() << std::endl;
		box.pop();
		val++;

		if (val >= 5)
			break;
	}
}

int learnproducerconsumer() {

	std::thread cr(consumer);
	std::thread pr(producer);

	pr.join(); cr.join();


	return -1;
}