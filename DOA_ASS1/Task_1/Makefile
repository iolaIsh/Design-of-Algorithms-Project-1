all: birds getData

birds: birds_B/birds.c
	gcc -O3 birds_B/birds.c -o birds

getData: analysis/getDatmaka.c
	gcc -O3 analysis/getData.c -o getData

clean:
	rm -f birds getdata