#include <stdio.h>
#include "PAL/Mutex.h"

int main(void)
{
	void *mtx = NULL;

	if (MutexCreate(&mtx, MUTEX_FAST) != 0) {
		printf("MutexCreate failed\n");
		return 1;
	}

	if (MutexEnter(mtx) != 0) {
		printf("MutexEnter failed\n");
		return 1;
	}
	printf("mutex entered\n");

	if (MutexLeave(mtx) != 0) {
		printf("MutexLeave failed\n");
		return 1;
	}

	if (MutexDestory(mtx) != 0) {
		printf("MutexDestory failed\n");
		return 1;
	}

	printf("mutex demo ok\n");
	return 0;
}
