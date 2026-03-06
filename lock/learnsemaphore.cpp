#include<iostream>
#include<thread>
#include<mutex>
#include<semaphore>
#include<queue>
#include<string>
#include<chrono>
#include<atomic>

static std::mutex mtx;
static std::counting_semaphore<10> slots_available(10);
static std::counting_semaphore<10>items_available(0);
static std::queue<std::string> tasks{};
static int counter = 0;
static std::atomic<bool> done{false};


void static producer() {

	while (true) {
		slots_available.acquire();

		std::unique_lock lock(mtx);

		tasks.push("New Task " + std::to_string(++counter));
		std::cout << "pushing new task " << counter << std::endl;
		lock.unlock();


		items_available.release();

		if( counter %3 == 0)
		std::this_thread::sleep_for(std::chrono::milliseconds(5));

		if (counter > 30)
			break;
	}

	done = true;
}

void static consumer() {

	while (true) {
		if (items_available.try_acquire_for(std::chrono::milliseconds(100))) {
			std::unique_lock<std::mutex> lock(mtx);

			if (!tasks.empty()) {
				std::cout << "processing " << tasks.front() << std::endl;
				tasks.pop();
				lock.unlock();
				slots_available.release();
			}
		} else if (done) {
			// Producer is done and timed out waiting for items
			std::lock_guard<std::mutex> lock(mtx);
			if (tasks.empty()) {
				std::cout << "Consumer exiting" << std::endl;
				break;
			}
		}
	}


}


void learnsemaphore() {
	
	std::thread  pr(producer);
	std::thread  cr(consumer);

	pr.join(); cr.join();

}

int main() {

	//learnsemaphore();
	return 0;
}