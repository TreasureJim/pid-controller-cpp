CFLAGS = -Wall -Wextra -std=c++23

pid.o: pid.cpp
	g++ $(CFLAGS) -c pid.cpp 

heater: examples/heater.cpp pid.o
	g++ $(CFLAGS) -o $@ $^

plot_heater:
	python examples/plot.py heater.out
	python examples/plot.py heater_nonlinear.out

clean: 
	rm pid.o
