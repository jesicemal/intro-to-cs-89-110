#include <stdio.h>
#include <math.h>

//Jesi Cemal
//U24909403

void main() {
	int x;
	printf("1: primes\n2: goldbach\n3: lychrel\n4: max set\n");
	scanf("%d", &x);
	switch (x) {
	case 1:
		Primes();
		break;
	case 2:
		goldbach();
		break;
	case 3:
		lychrel();
		break;
	case 4:
		maxset();
		break;
	default:
		printf("Wrong option!\n");
		break;
	}

}


int isPrime(int);
int bigPrime(int);
int goldbach() {
	for (int eveNum = 4; eveNum < bigprime() * 2; eveNum = eveNum + 2) {
		for (int i = 2; i < SIZE; i++) {
			if (isPrime(i) && isPrime(eveNum - i)) {
				if (eveNum - i > 1) {
					if (i <= eveNum / 2) {
						printf("%d = %d + %d\n", eveNum, i, eveNum - i);
					}
				}
			}
		}
	}
	return 0;
}
int isPrime(int num) {
	for (int count = 2; count < num; count++) {
		if (num % count == 0 && num != 2) {
			return 0;
		}
	}
	return 1;
}
int bigprime()
{
	int prime = 0;
	int max = 0;
	for (int i = 0; i < SIZE; i++)
	{
		if (isPrime(i) == 0)
			max = i;
	}
	return max;
}

int lychrel() {
	int reverse, rmd = 0, count, same;
	int num = 1;
	int limit = LIMIT;
	for (int i = 1; i < LIMIT; i++) {
		num = i;
		same = i;
		reverse = 0;
		while (num != 0)
		{
			rmd = num % 10;
			reverse = reverse * 10 + rmd;
			num = num / 10;
		}
		if (i == reverse) {
			printf("%d\n", i);
		}
		else {
			count = 0;
			while (i != reverse) {
				count++;
				if (count <= 1) {
					printf("%d:%d+%d=%d", i, i, reverse, reverse + i);
				}
				else {
					printf(":%d+%d=%d", i, reverse, reverse + i);
				}
				i = i + reverse;
				limit = i;
				reverse = 0;
				while (limit != 0) {
					rmd = limit % 10;
					reverse = reverse * 10 + rmd;
					limit = limit / 10;
				}
			}
			printf("\n");
		}
		i = same;
	}
}
int Primes() {
	int num = 0, count = 0, prime = 0;
	int i[SIZE];
	for (num = 2; num <= SIZE; num++)
	{
		prime = 1;
		for (count = 2; count < num; count++) {
			if (num % count == 0)
			{
				prime = 0;
				break;
			}
		}
		if (prime)
			printf("%d ", num);
	}

}
int count(int);
int maxset() {
	int length = 0;
	int arr[SIZE];
	int value = 0;
	int max = 1;
	int countern = 0;
	printf("Enter the number of elements\n");
	scanf("%d", &length);
	for (int i = 0; i < (length - 1); i++)
	{
		scanf("%d ", &value);
		arr[i] = value;
	}

	countern = count(arr, 0, length, 0);
	printf("%d", countern + 1);
}

int count(int arr[], int idx, int length, int former)//function counts the longest sequence
{
	//stop running when there is nothing
	if (idx == length)
		return 0;

	int exc = count(arr, idx + 1, length, former);

	// include the current element if it is bigger than the former
	int inc = 0;
	if (arr[idx] > former)
		inc = 1 + count(arr, idx + 1, length, arr[idx]);

	// return maximum 
	return fmax(inc, exc);
}