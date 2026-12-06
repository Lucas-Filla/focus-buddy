#pragma once

#include <string>
#include <vector>

namespace overlay {

	bool create(int width, int height);
	void present(const unsigned char* rgba, int width, int height);
	bool shouldClose();
	void destroy();

	void setMenu(const std::vector<std::string>& items);
	int takeMenuChoice();

}