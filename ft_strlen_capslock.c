/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_strlen_capslock.c                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: tomperei <tomperei@student.42lehavre.fr>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 15:04:37 by tomperei         #+#    #+#              */
/*   Updated: 2026/12/06 15:04:37 by tomperei        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

/*
 * La longueur clignote sur le voyant Verr. Maj : un éclair long par
 * dizaine, un court par unité. Linux seulement, avec sudo.
 *
 *   cc ft_strlen_capslock.c -o capslock && sudo ./capslock "salut"
 */
#include <glob.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifndef LEDS
# define LEDS "/sys/class/leds/*::capslock"
#endif
#define MAX_LEDS 8
#define LONG_MS 700
#define SHORT_MS 180
#define GAP_MS 300

typedef struct s_led
{
	char	dir[256];
	char	trigger[64];
	char	brightness[16];
}	t_led;

static volatile sig_atomic_t	g_stop;

static void	on_signal(int sig)
{
	(void)sig;
	g_stop = 1;
}

static void	pause_ms(int ms)
{
	struct timespec	t;

	if (g_stop)
		return ;
	t.tv_sec = ms / 1000;
	t.tv_nsec = (ms % 1000) * 1000000L;
	nanosleep(&t, NULL);
}

static int	read_attr(const char *dir, const char *name, char *buf, int size)
{
	char	path[320];
	FILE	*f;
	size_t	n;

	snprintf(path, sizeof(path), "%s/%s", dir, name);
	f = fopen(path, "r");
	if (!f)
		return (0);
	n = fread(buf, 1, size - 1, f);
	buf[n] = '\0';
	buf[strcspn(buf, "\n")] = '\0';
	fclose(f);
	return (1);
}

/* sysfs refuse une valeur au moment de l'écriture : fclose le dit */
static int	write_attr(const char *dir, const char *name, const char *value)
{
	char	path[320];
	FILE	*f;

	snprintf(path, sizeof(path), "%s/%s", dir, name);
	f = fopen(path, "w");
	if (!f)
		return (0);
	fputs(value, f);
	return (fclose(f) == 0);
}

/* « none rfkill-any [kbd-capslock] ... » : le déclencheur actif est entre crochets */
static void	active_trigger(const char *list, char *out, int size)
{
	const char	*open;
	const char	*close;

	open = strchr(list, '[');
	close = open ? strchr(open, ']') : NULL;
	if (!open || !close)
		snprintf(out, size, "none");
	else
		snprintf(out, size, "%.*s", (int)(close - open - 1), open + 1);
}

static int	take_leds(t_led *leds)
{
	glob_t	g;
	char	list[4096];
	size_t	i;
	int		n;

	n = 0;
	if (glob(LEDS, 0, NULL, &g) != 0)
		return (0);
	i = 0;
	while (i < g.gl_pathc && n < MAX_LEDS)
	{
		snprintf(leds[n].dir, sizeof(leds[n].dir), "%s", g.gl_pathv[i++]);
		if (!read_attr(leds[n].dir, "trigger", list, sizeof(list))
			|| !read_attr(leds[n].dir, "brightness", leds[n].brightness, 16)
			|| !write_attr(leds[n].dir, "trigger", "none"))
			continue ;
		active_trigger(list, leds[n].trigger, sizeof(leds[n].trigger));
		n++;
	}
	globfree(&g);
	return (n);
}

/* le déclencheur d'abord, puis l'état d'avant (écrire 0 le débrancherait) */
static void	give_back(t_led *leds, int n)
{
	while (n-- > 0)
	{
		write_attr(leds[n].dir, "trigger", leds[n].trigger);
		if (strcmp(leds[n].brightness, "0") != 0)
			write_attr(leds[n].dir, "brightness", leds[n].brightness);
	}
}

static void	set_all(t_led *leds, int n, const char *value)
{
	while (n-- > 0)
		write_attr(leds[n].dir, "brightness", value);
}

static void	flash(t_led *leds, int n, int ms)
{
	if (g_stop)
		return ;
	set_all(leds, n, "1");
	pause_ms(ms);
	set_all(leds, n, "0");
	pause_ms(GAP_MS);
}

/* ne rend pas la longueur : 0 si elle a clignoté, -1 sans voyant */
int	ft_strlen(char *str)
{
	t_led	leds[MAX_LEDS];
	int		len;
	int		n;
	int		i;

	len = 0;
	while (str[len])
		len++;
	n = take_leds(leds);
	if (n == 0)
		return (-1);
	set_all(leds, n, "0");
	pause_ms(1200);
	i = 0;
	while (i++ < len / 10)
		flash(leds, n, LONG_MS);
	pause_ms(GAP_MS * 2);
	i = 0;
	while (i++ < len % 10)
		flash(leds, n, SHORT_MS);
	pause_ms(800);
	give_back(leds, n);
	return (0);
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;

	if (argc != 2)
	{
		fprintf(stderr, "usage : sudo %s \"chaîne\"\n", argv[0]);
		return (2);
	}
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = on_signal;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGTERM, &sa, NULL);
	if (ft_strlen(argv[1]) < 0)
	{
		fprintf(stderr, "Aucun voyant Verr. Maj accessible. Avec sudo ?\n");
		return (1);
	}
	return (0);
}
