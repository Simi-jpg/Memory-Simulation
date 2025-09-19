main: main0.o ObjectManager.o
	clang++ -Wall ObjectManager.o main0.o -o main

main0.o: main0.c
	clang++ -Wall main0.c -o main0.o

ObjectManager.o: ObjectManager.c
	clang++ -Wall -c ObjectManager.c -o ObjectManager.o

main1: main1.o ObjectManager.o
	clang++ -Wall ObjectManager.o main1.o -o main1

main1.o: main1.c
	clang++ -Wall main1.c -o main1.o

main2: main2.o ObjectManager.o
	clang++ -Wall ObjectManager.o main2.o -o main2

main2.o: main2.c
	clang++ -Wall main2.c -o main2.o

main5: main5.o ObjectManager.o
	clang++ -Wall ObjectManager.o main5.o -o main5

main5.o: main5.c
	clang++ -Wall main5.c -o main5.o

clean:
	rm -f ObjectManager.o main0.o main		