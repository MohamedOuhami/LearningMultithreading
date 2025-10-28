// LearningMultithreading.h : Include file for standard system include files,
// or project specific include files.

#pragma once

#include <iostream>
#include <thread>

using namespace std;

void myFunc1();
void myFunc2();
void passingFuncPointers(int a);
void increment();
void incrementWithUniqueLock();
void incrementWithLockGuard();

void consumer();

void producer();

void increment_counter();

void thread_function(int id);
// Defining my Functors
class SumFunctor {
public:
	int n;

	// Constructor
	SumFunctor(int a) : n(a) {}

	// Overload the () operator to make It callable
	void operator()() const {
		cout << "This functor has the value " << n << endl;
	};
};

// A class that has static and non-static function members
class MyClass {
public :
	void nonStaticFunc(int a) {
		cout << "Called from the non-static function" << endl;
	}

	static void staticFunc(int b) {
		cout << "Called from the static function" << endl;
	}
};

