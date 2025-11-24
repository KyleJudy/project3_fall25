rsh: rsh.c
	gcc -g -o rsh -Wall -std=gnu11 rsh.c

rsh-llama: rsh-llama.c
	gcc -g -o rsh -Wall -std=gnu11 rsh-llama.c

myspawn: myspawn.c
	gcc -g -o myspawn -Wall -std=gnu11 myspawn.c

@PHONY: clean

clean:
	rm -f rsh
