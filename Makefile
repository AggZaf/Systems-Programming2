all:	nfs_console nfs_client nfs_manager

nfs_console:	nfs_console.o common.o
	g++ -o nfs_console nfs_console.o common.o

nfs_client:	nfs_client.o common.o
	g++ -o nfs_client nfs_client.o common.o

nfs_manager: nfs_manager.o common.o
	g++ -o nfs_manager nfs_manager.o common.o -lpthread

common.o: common.cpp
	g++ -c common.cpp

nfs_console.o: nfs_console.cpp
	g++ -c nfs_console.cpp

nfs_client.o: nfs_client.cpp
	g++ -c nfs_client.cpp

nfs_manager.o: nfs_manager.cpp
	g++ -c nfs_manager.cpp

clean:
	rm -f *.o
	rm -f nfs_console nfs_client nfs_manager
