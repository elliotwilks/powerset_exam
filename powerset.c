
/*
Allowed functions: atoi, printf, fprintf, malloc, calloc,
realloc, free, stdout, write.

Write a program that will take as argument an integer n followed
by a set s of distinct integers. Your program should display all
the subsets of s whose sum of elements is n.

The order of the numbers in the subset must be the same order
from the initial set s.

This way, you should not have any duplicates (eg: '1 2' and '2 1').

    First number
EXAMPLE    ^
./powerset 5 1 2 3 4 5
			 ^ ^ ^ ^ ^
			 Set of numbers

			 OUTPUT VALID
1 4
2 3
5

OUTPUT VALID
2 3
5
1 4

OUPUT NOT VALID:
4 1		< Order of the numbers is not correct
3 2		< Order of the numbers is not correct
5

If has malloc error program should exit with the code 1.

EXAMPLE
$> ./powerset 3 1 0 2 4 5 3 | cat -e
3$
0 3$
1 2$
1 0 2$

$> ./powerset 12 5 2 1 8 4 3 7 11 | cat -e
8 4$
1 11$
1 4 7$
1 8 3$
2 3 7$
5 7$
5 4 3$
5 2 1 4$

$> ./powerset 0 1 -1 | cat -e
$1 -1$

$> ./powerset 7 3 8 2 | cat -e

// Other tests:
$> ./powerset 100 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 | cat -e
...
$> ./powerset -1 1 2 3 4 5 -10 | cat -e
...
$> ./powerset 0 -1 1 2 3 -2 | cat -e
...
$> ./powerset 13 65 23 3 4 6 7 1 2 | cat -e
...
$> ./powerset 10 0 1 2 3 4 5 6 7 8 9 | cat -e
.
*/

#include <stdlib.h>
#include <stdio.h>

void	explore(int *set, int *subset, int size, int sub_size, int index, int target, int current_sum)
{
	int		i;

	i = 0;
	if (current_sum == target)
	{
		while (i < sub_size)
		{
			if (i > 0)
				printf(" ");
			printf("%d", subset[i]);
			i++;
		}
		printf("\n");
	}
	i = index;
	while (i < size)
	{
		subset[sub_size] = set[i];
		explore(set, subset, size, sub_size + 1, i + 1, target, current_sum + set[i]);
		i++;
	}
}


/*
DESCRIPTION
Create two spaces in memory, 1) for the total set and 2) for the subset.
*/
int	main(int argc, char **argv)
{
	int		i;

	if (argc < 2)
		return (0);  // Arg check

	int	target = atoi(argv[1]); // setting target as the first number in the arguments
	int	size = argc - 2;  // size of ths set / number of numbers in the set

	int	*set = malloc(size * sizeof(int));  // creating the memory for the set
	if (set == NULL)
		return (1);

	int	*subset = malloc(size * sizeof(int)); // creating some memory space for the subset numbers we will test.
	if (subset == NULL)
	{
		free(set);
		return (1);
	}

	i = 0;
	while (i < size)
	{
		set[i] = atoi(argv[i + 2]);
		i++;
	}

	explore(set, subset, size, 0, 0, target, 0);

	free(set);
	free(subset);
	return (0);
}
