#include <math.h>
#include <stdio.h>
#include <string.h>

const int maxd = 110;
const int maxc = 1010;
const int maxu = 1210;

struct beer {
	char name[255];
	int unit6; // 1/6th units of alcohol
	int cost; // cents
};

int readcost()
{
	int i,f;
	scanf("%d.%d",&i,&f);
	return 100*i+f;
}

int main()
{
	int m, u, d, f;

	struct beer beers[maxd];
	int reach[maxu]; // Be careful that this doesn't exhaust stack space.
	int used[maxd];

	m = readcost();
	scanf("%d.%d %d\n",&u,&f,&d);
	if ( f%5!=0 ) {
		printf("IMPOSSIBLE\n");
		return 0;
	}
	u = 6*u+3*(f/5);

	for(int i=0; i<d; i++) {
		int perc, frac;
		scanf("%s %d 1/%d ",beers[i].name,&perc,&frac);
		beers[i].unit6 = perc*6/frac;
		beers[i].cost = readcost();
	}

	for(int j=0; j<maxu; j++)
		reach[j] = -2;

	reach[0] = -1;
	for(int j=0; j<=u; j++) {
		if ( reach[j]==-2 ) continue;
		for(int b=0; b<d; b++) {
			if ( j+beers[b].unit6<=u ) {
				reach[j+beers[b].unit6] = b;
			}
		}
	}

	if ( reach[u]==-2 ) {
		printf("IMPOSSIBLE\n");
		return 0;
	}

	for(int i=0; i<d; i++) used[i] = 0;
	while ( u!=0 ) {
		int b = reach[u];
		if ( b==-2 ) {
			fprintf(stderr,"error: b=-2 at %d\n",u);
			return 1;
		}
		fprintf(stderr,"using beer %d: %s\n",b,beers[b].name);
		used[b]++;
		u -= beers[b].unit6;
	}

	for(int i=0; i<d; i++) {
		if ( used[i]>0 ) {
			printf("%s %d\n",beers[i].name,used[i]);
		}
	}

	return 0;
}
