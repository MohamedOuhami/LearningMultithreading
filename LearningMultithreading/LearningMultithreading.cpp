// LearningMultithreading.cpp : Defines the entry point for the application.
//

#include "LearningMultithreading.h"
#include <mutex>

using namespace std;


int number = 0;
int shared_data = 0
;
// Create the mutex
mutex mtx;

// Create a conditino for spurious wakeup
bool data_ready = false;

// Create the condition variable
condition_variable cv;

// Creats an atomic object that holds an int value
atomic<int> counter(0);

// Initialize an atomic flag
atomic_flag flag = ATOMIC_FLAG_INIT; // False

void thread_function(int id) {

	for (int i = 0; i < 5; i++) {

		// A spinlock for the other thread to wait in while the other finishes its job
		// the flag.test_and_set(memory_order_acquire) gets the current value of the flag if its true stay in the spinlock
		// And then set its value to memory_order_acquire

		/*
		Release: “I’m done with my changes; anyone who locks after me must see them.”

		Acquire: “I’m locking; I want to see all changes made before the release.”
		*/
		while(flag.test_and_set(memory_order_acquire)){}

		// Now the actual section to perform
		cout << "Thread " << id << " is running" << endl;

		// Here, we are clearing the flag for release
		flag.clear(memory_order_release);
	}
}

void increment_counter() {

	for (int i = 0; i < 1000; i++) {
		// Increment the counter atomically
		counter.fetch_add(1);
	}
}

void consumer() {

	unique_lock<mutex> lock(mtx, defer_lock);

	lock.lock();
	
	// Wait for the data to be ready by getting a notification from the cv or for data_ready to be true
	cv.wait(lock, []() {return data_ready; });

	// When finished cout that the data is now ready
	cout << "Data consumed" << endl;

}

void producer() {
	// Simulate some processing

	this_thread::sleep_for(chrono::seconds(4));

	// Lock the release
	unique_lock<mutex> lock(mtx,defer_lock);
	lock.lock();

	// COut that data was created
	cout << "The data was produced" << endl;

	cv.notify_one();

	this_thread::sleep_for(chrono::seconds(1));
	// Return the variable
	data_ready = true;
	lock.unlock();
}

void increment() {

	// lock the thread
	mtx.lock();

	for (int i = 0; i < 100000; i++) {
		number++;
	}

	// After finishing, unlock the mutex
	mtx.unlock();
}

void incrementWithUniqueLock() {

	// Create a unique lock with defer
	unique_lock<mutex> lock(mtx, defer_lock);

	// Explicitely acquire the lock
	lock.lock();

	// Safely modify the shared data
	shared_data += 2;

	// Unlock the lock
	lock.unlock();
}

void incrementWithLockGuard() {

	// Create the lockguard and it locks immediately
	lock_guard<mutex> lock(mtx);

	shared_data += 2;

}

int main()
{

	//// Create a new thread that takes the myFunc as the callable function
	//thread first_thread(myFunc1);
	//thread second_thread(myFunc2);

	//// We can check whether a thread is joinable
	//if (!first_thread.joinable() || !second_thread.joinable()) {
	//	cout << "The threads are not ready to join" << endl;
	//}

	//// Make the main thread for the subthread to finish
	//first_thread.join();

	//// Detach the thread from the main
	//second_thread.detach();

	//// Make the thread sleep for 1 second
	//cout << "The main thread is sleeping for 1 second" << endl;
	//this_thread::sleep_for(chrono::seconds(1));

	//// Creating the thread using function object/pointer
	//thread t3(passingFuncPointers, 4);

	//t3.join();

	//// Creating a thread using a lambda
	//int n = 4;
	//thread t4([](int n) {
	//	cout << "Called from a lambda with n = " << n << endl;
	//	},n);

	//t4.join();

	//// Create a thread from the functor
	//thread t5(SumFunctor(3));

	//t5.join();

	//// Create a thread using static and non-static functions
	//MyClass obj;

	//thread t6(&MyClass::nonStaticFunc,&obj,1);
	//thread t7(&MyClass::staticFunc, 3);

	//t6.join();

	//t7.join();

	//// Create 2 thread to use the increment function
	//thread t8(incrementWithUniqueLock);
	//thread t9(incrementWithUniqueLock);
	//thread t10(incrementWithLockGuard);
	//thread t11(incrementWithLockGuard);

	//// Join the 2 threads
	//t8.join();
	//t9.join();
	//t10.join();
	//t11.join();


	//// Without the mutex, the thread might increment at the same time, so we it's like we lost increment
	//// This repeats thousands of times
	//// This is why we need mutexes
	//cout << "The final value of number : " << shared_data << endl;

	/*thread consumer_therad(consumer);
	thread producer_thread(producer);

	consumer_therad.join();
	producer_thread.join();*/

	//thread t1(increment_counter);
	//thread t2(increment_counter);

	//t1.join();
	//t2.join();

	//// Get the value atomically
	//cout << "The value of the counter is " << counter.load() << endl;

	thread t1(thread_function, 1);
	thread t2(thread_function, 2);

	t1.join();
	t2.join();
	cout << "Main thread finished" << endl;
	return 0;
}


void myFunc1() {
	cout << "Hello from the thread 1, with the id " << this_thread::get_id() << endl;
}

void myFunc2() {
	cout << "Hello from the thread 2, with the id " << this_thread::get_id() << endl;
}

void passingFuncPointers(int a) {
	cout << "Received the Integer a = " << a << endl;
}