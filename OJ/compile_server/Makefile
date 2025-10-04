compile_server:compile_server.cc
	g++ -o $@ $^ -std=c++17 -lseccomp -ljsoncpp -lpthread
.PHONY:clean
clean:
	rm -rf compile_server