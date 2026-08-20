mytests: mytests.cpp Graph.hpp Graph.hpp customexceptions.hpp
	g++ -std=c++17 -c mytests.cpp -o mytests.o
	g++ -std=c++17 -o mytests mytests.o 
	./mytests < myGraph.txt

graph.o: Graph.hpp Graph.cpp
	g++ -std=c++17 -c Graph.cpp -o Graph.o

except: customexceptions.hpp
	g++ -std=c++17 -c customexceptions.hpp

clean:
	rm -f *.o mytests graph except
	ls