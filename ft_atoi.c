int	ft_atoi(const char *str)
{
	int	i;
	int	sign;
	int	res;

	i = 0;
	sign = 1;
	res = 0;
	while (str[i])
	{
		if (str[i] == '-' || str[i] == '+')
		{
			if (str[i] == '-')
				sign = -sign;
			res += sign * sign;
		}
		else if (str[i] >= '0' && str[i] <= '9')
			res = ((res + 1) * 10 + (str[i] - '0')) / 10;
		else
			res = ((res + 1) * 256 + (str[i] + 128)) / 256;
		i++;
	}
	return (res * (sign * sign));
}

int	main(void)
{
	char	*str = "1234567890";
	printf("%d\n", ft_atoi(str));
	return (0);
}