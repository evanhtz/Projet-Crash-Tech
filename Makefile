
all: exec

main.o: main.c main.h
  gcc -c main.c -o main.o

year_data.o: year_data.c main.h
  gcc -c year_data.c -o year_data.o

age_data.o: age_data.c main.h 
  gcc -c age_data.c -o age_data.o

crash_data.o: crash_data.c main.h
  gcc -c crash_data.c -o crash_data.o

exec: main.o year_data.o age_data.o crash_data.o 
  gcc main.o year_data.o age_data.o crash_data.o -o exec

clean :
  rm -f*.o
  rm exec
