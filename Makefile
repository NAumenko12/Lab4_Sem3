CXX = g++
CPPFLAGS = -include common/vector.cpp
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -pthread

COMMON = common/arguments.cpp common/stopwatch.cpp

RACE = race/main.cpp race/race.cpp race/benchmark.cpp \
       race/mutex_primitive.cpp race/semaphore.cpp race/barrier.cpp \
       race/spin_lock.cpp race/spin_wait.cpp race/monitor.cpp

BIRTHS = births/main.cpp births/date.cpp births/period.cpp births/age_stats.cpp \
         births/generator.cpp births/processor.cpp births/sequential.cpp births/parallel.cpp

PHILOSOPHERS = philosophers/main.cpp philosophers/table.cpp philosophers/philosopher.cpp \
               philosophers/fork.cpp philosophers/console.cpp

all: task1 task2 task3

task1: $(COMMON) $(RACE)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

task2: $(COMMON) $(BIRTHS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -O2 $^ -o $@

task3: $(COMMON) $(PHILOSOPHERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

clean:
	rm -f task1 task2 task3
