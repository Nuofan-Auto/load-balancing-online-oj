oj_server:src/oj_server.cc
	g++ -o $@ $^ -std=c++17 -lctemplate -lpthread -ljsoncpp -lmysqlclient -lssl -lcrypto
.PHONY:clean
clean:
	rm -rf oj_server
