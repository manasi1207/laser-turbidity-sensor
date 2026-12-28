CXX ?= c++
.PHONY: test clean
test:
	mkdir -p build
	$(CXX) -std=c++11 -O2 -Wall -Wextra -Werror -Iinclude host/test_sensor.cpp -o build/test_sensor
	./build/test_sensor
	$(CXX) -std=c++11 -O2 -Wall -Wextra -Werror -Iinclude -Ihost/mock src/main.cpp host/test_acquisition.cpp -o build/test_acquisition
	./build/test_acquisition
clean:
	rm -rf build
