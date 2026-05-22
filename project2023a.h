#include <stdio.h>
#include <stdbool.h>

struct hand {
	char cards[13][3];
};

int readFromInput(struct hand A[]) {
	int N, i, j;
	scanf("%d", &N);
	for (i = 0; i < N; i++) {
		for (j = 0; j < 13; j++) {
			scanf("%s",A[i].cards[j]);
		}
	}
	return N;
}

void printHand(struct hand A)
{
	int i, cS = 0, cH = 0, cD = 0, cC = 0;
	char spades[13];
	char hearts[13];
	char diamonds[13];
	char clubs[13];
	for (i = 0; i < 13; i++)
	{
		if (A.cards[i][1] == 'S')
			spades[cS++] = A.cards[i][0];
		if (A.cards[i][1] == 'H')
			hearts[cH++] = A.cards[i][0];
		if (A.cards[i][1] == 'D')
			diamonds[cD++] = A.cards[i][0];
		if (A.cards[i][1] == 'C')
			clubs[cC++] = A.cards[i][0];
	}
	printf("SPADES:   ");
	for (i = 0; i < cS; i++)
	{
		printf("%c ", spades[i]);
	}
	printf("\n");
	printf("HEARTS:   ");
	for (i = 0; i < cH; i++)
	{
		printf("%c ", hearts[i]);
	}
	printf("\n");
	printf("DIAMONDS: ");
	for (i = 0; i < cD; i++)
	{
		printf("%c ", diamonds[i]);
	}
	printf("\n");
	printf("CLUBS:    ");
	for (i = 0; i < cC; i++)
	{
		printf("%c ", clubs[i]);
	}
	printf("\n");
}

bool balanced(struct hand A)
{
	int i,cS = 0, cH = 0, cD = 0, cC = 0;
	for (i = 0; i < 13; i++)
	{
		if (A.cards[i][1] == 'S')
			cS++;
		if (A.cards[i][1] == 'H')
			cH++;
		if (A.cards[i][1] == 'D')
			cD++;
		if (A.cards[i][1] == 'C')
			cC++;
	}
	return (cS >= 2 && cH > 2 && cD > 2 && cC > 2) || (cS > 2 && cH >= 2 && cD > 2 && cC > 2) || (cS > 2 && cH > 2 && cD >= 2 && cC > 2) || (cS > 2 && cH > 2 && cD > 2 && cC >= 2);
}

int hcp(struct hand a) {
	int points=0;
	for (int i=0; i<13; i++) {
		if (a.cards[i][0]=='A') {
			points+=4;
		}
		if (a.cards[i][0]=='K') {
			points+=3;
		}
		if (a.cards[i][0]=='Q') {
			points+=2;
		}
		if (a.cards[i][0]=='J') {
			points+=1;
		}
	}
	return points;
}

int declarer(struct hand A)
{
	int i,cS = 0, cH = 0, cD = 0, cC = 0;
	for (i = 0; i < 13; i++)
	{
		if (A.cards[i][1] == 'S')
			cS++;
		if (A.cards[i][1] == 'H')
			cH++;
		if (A.cards[i][1] == 'D')
			cD++;
		if (A.cards[i][1] == 'C')
			cC++;
	}
	int count = 0;
	if (cS > 4)
		count += cS - 4;
	if (cH > 4)
		count += cH - 4;
	if (cD > 4)
		count += cD - 4;
	if (cC > 4)
		count += cC - 4;
	return count;
}


void response(struct hand A)
{
	int i, cS = 0, cC = 0, cD = 0, cH = 0;
	int pointso = hcp(A);
	int pointsd = declarer(A);
	bool bal = balanced(A);
	int sump = pointso + pointsd;

	for (i = 0; i < 13; i++)
	{
		if (A.cards[i][1] == 'S')
			cS++;
		if (A.cards[i][1] == 'H')
			cH++;
		if (A.cards[i][1] == 'D')
			cD++;
		if (A.cards[i][1] == 'C')
			cC++;
	}

	if (sump < 13 && bal)
		printf("PASS");
	else if (pointso >= 15 && pointso <= 17 && bal)
		printf("1NT");
	else if (pointso >= 20 && pointso <= 21 && bal)
		printf("2NT");
	else if (pointso > 21)
		printf("2 CLUBS");
	else if (sump > 12 && pointso < 22)
	{
		if (cS >= 5 && cH <= 5)
			printf("1 SPADES");
		else if (cH >= 5 && cS < cH)
			printf("1 HEARTS");
		else if (cD >= 4 && (cH + cS + cC <= 12))
			printf("1 DIAMONDS");
		else if (cS < 5 && cH < 5 && cD < 4)
			printf("1 CLUBS");
	}
	printf("\n");
}


int readFromFile(struct hand A[]) {
	char filename[100];
	int N, i, j;
    FILE *filepointer;
	
	scanf("%s",filename);
	
	filepointer=fopen(filename, "r");
	
	fscanf(filepointer, "%d", &N);

	for (i = 0; i < N; i++) 
	{
		for (j = 0; j < 13; j++) 
		{
			fscanf(filepointer, "%s", A[i].cards[j]);
		}
	}
	
	fclose(filepointer);
	return N;
}

void saveData(struct hand a[], int N) {
	char filename[100];
    int j, i;
    FILE *filepointer;

	scanf("%s",filename);
	
	
	filepointer = fopen(filename, "w");
	
    for (j = 0; j < N; j++)
    {

        fprintf(filepointer, "SPADES:   ");
    	for (i = 0; i < 13; i++) 
    		if (a[j].cards[i][1] == 'S') 
    			fprintf(filepointer, "%c ", a[j].cards[i][0]);
    	fprintf(filepointer, "\n");
    	
    	
    	fprintf(filepointer, "HEARTS:   ");
    	for (i = 0; i < 13; i++) 
    		if (a[j].cards[i][1]=='H') 
    			fprintf(filepointer, "%c ", a[j].cards[i][0]);
    	fprintf(filepointer, "\n");

    	fprintf(filepointer, "DIAMONDS: ");
    	for (i = 0; i < 13; i++) 
    		if (a[j].cards[i][1]=='D') 
    			fprintf(filepointer, "%c ", a[j].cards[i][0]);
    	fprintf(filepointer, "\n");
    
    	fprintf(filepointer, "CLUBS:    ");
    	for (i = 0; i < 13; i++) 
    		if (a[j].cards[i][1]=='C') 
    			fprintf(filepointer, "%c ", a[j].cards[i][0]);
    	fprintf(filepointer, "\n\n");
    }
    
	fclose(filepointer);
}