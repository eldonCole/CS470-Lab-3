all: roundrobin srtf

roundrobin: RoundRobin.c
	gcc -o roundrobin RoundRobin.c

srtf: SJF.c
	gcc -o SJF SJF.c
clean:
	rm -f roundrobin srtf
