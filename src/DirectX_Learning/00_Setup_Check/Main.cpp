#include "TestHeader.h"

#include <iostream>


int main() {
	TestApp app;

	if (!app.initialize()) {
		std::cout << "Initialization failed!" << std::endl;
		return -1;
	}

	std::cout << "Success!" << std::endl;

	return 0;
}









