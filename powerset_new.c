#include <stdlib.h>
#include <stdio.h>

/*
DESCRIPTION
Functions job is to print the subset. It is passed an
int array and it must print out this int array. This
is similiar to putstr but it must print a space between
each number apart from the last integer.
*/
void	ft_print_sub(int len, int *sub)
{
	int i;

	i = 0;
	while (i < len)
	{
		printf("%d", sub[i]);
		if (i < len - 1)
			printf(" ");
		i++;
	}
	printf("\n");
}

/*
DESCRIPTION
This solves what variations of subsets will add / sum upto the
value of target. It is able to do this by using two if statements
if the index == size. Size is the number of numbers in the set.
and the sum == the sum of the numbers in the subset. Then print
out the subset and return.

PARAMETERS
@index
@sum
@len
@target
@arr
@sub
@size
*/
void	ft_solve(int index, int sum, int len, int target, int *arr, int *sub, int size)
{
	if (index == size)
	{
		if (sum == target)
			ft_print_sub(len, sub);
		return ;
	}
	sub[len] = arr[index];
	ft_solve(index + 1, sum + sub[len], len + 1, target, arr, sub, size);
	ft_solve(index + 1, sum, len, target, arr, sub, size);
}


/*
DESCRIPTION
Creating the memory. Setting the target and the size variables.
Filling the array memory. Calling the solve function. Freeing
the memory.
*/
int main(int argc, char **argv)
{
	int	target;
	int	*arr;
	int	*sub;
	int	size;
	int	i;

	target = atoi(argv[1]);
	size = argc - 2;				// all the numbers apart from the first one. Also not the program name argument

	arr = malloc(sizeof(int) * size); // creating memory for he array of numbers (set of numbers)
	if (arr == NULL)
		return (1);

	sub = malloc(sizeof(int) * size); // creating the memory for the subset (subset of numbers)
	if (sub == NULL)
	{
		free (arr);
		return (1);
	}
	// Filling the set or array memory
	i = 0;
	while (i < size)
	{
		arr[i] = atoi(argv[i + 2]); // remember not to include the first two arguments as they are not needed
		i++;
	}
	// Pass into the main solve function, free the memory and return.
	ft_solve(0, 0, 0, target, arr, sub, size);
	free(arr);
	free(sub);
	return (0);
}
