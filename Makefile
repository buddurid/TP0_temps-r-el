all : ex1 ex2 ex3 ex4 ex5 ex6 ex7 exercice1 exercice2

ex1 : ex1.c
	gcc -o ex1 ex1.c -lpthread

ex2 : ex2.c
	gcc -o ex2 ex2.c -lpthread

ex3 : ex3.c
	gcc -o ex3 ex3.c -lpthread

ex4 : ex4.c
	gcc -o ex4 ex4.c -lpthread

ex5 : ex5.c
	gcc -o ex5 ex5.c -lpthread

ex6 : ex6.c
	gcc -o ex6 ex6.c -lpthread

ex7 : ex7.c
	gcc -o ex7 ex7.c -lpthread

exercice1 : exercice1.c
	gcc -o exercice1 exercice1.c -lpthread
	
exercice2 : exercice2.c
	gcc -o exercice2 exercice2.c -lpthread
