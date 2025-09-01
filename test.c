#include <unistd.h>

void	print_hex(int	a)
{

	char *hex = "0123456789abcdef";
	if(a >= 16)
		print_hex(a / 16);
	a = hex[a % 16];
	write(1, &a, 1);
}

int	main(void)
{
	print_hex(255);
}