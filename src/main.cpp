#include <iostream>
#include "core/engine.hpp"

int main(int argc, char** argv) {
	try {
		CAEngine cae;
		cae.init();
		cae.run();
	} catch (std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
