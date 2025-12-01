#Compiler
CXX = g++

#Compiler flags
##Debug: 
#CXXFLAGS = -g -DDEBUG -fsanitize=address -std=c++17 -Wall -Wextra

##Release:
CXXFLAGS = -O3 -std=c++17

#Source files
SOURCES = $(wildcard *.cpp)

#Header files 
HEADERS = $(wildcard *.h)

#Object files
OBJECTS = $(SOURCES:.cpp=.o)

#Executable name
EXECUTABLE = runPatolli

# Rules
all: $(EXECUTABLE)


$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(EXECUTABLE) 

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(EXECUTABLE) $(OBJECTS)