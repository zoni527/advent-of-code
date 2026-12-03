#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "../lib/libjv.h"

#define BUFLEN 4096

const char	*COLORS = "roygbv";

#define N_COLORS	6

size_t	color_to_index(char c)
{
	switch (c) {
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
		default: exit(1);
	}
}


int main(void)
{
	FILE	*file;

	if (!(file = fopen("./02_input.txt", "r")))
		return 1;

	char	buf[BUFLEN]	= {0};
	String	line		= {0};

	sReserve(&line, BUFLEN);

	if (!fgets(buf, BUFLEN, file))
		return 1;
	fclose(file);

	sCopyCStringTo(buf, &line);
	if (line.len && line.buf[line.len - 1] == '\n')
		sResize(&line, line.len - 1);

	// sCopyCStringTo("vbgyor", &line);

	size_t	color_counts[N_COLORS] = {0};

	for (size_t i = 0; i < line.len; ++i) {
		size_t	index = color_to_index(line.buf[i]);

		++color_counts[index];
	}

	printf("%s\n", "Color counts:");
	for (size_t i = 0; i < N_COLORS; ++i)
		printf("%c: %zu\n", *(COLORS + i), color_counts[i]);

	char	current = 'r';
	size_t	journey	= 0;
	bool	instructions_left = true;

	while (true) {
		// Are there still instructions present?
		instructions_left = false;
		for (size_t i = 0; i < N_COLORS; ++i)
			if (color_counts[i])
				instructions_left = true;
		if (!instructions_left)
			break;

		// Find color furthest away
		size_t	steps = 6;
		size_t	best_option = (color_to_index(current) + steps) % N_COLORS;

		while (!color_counts[best_option] && steps) {
			--steps;
			best_option = (color_to_index(current) + steps) % N_COLORS;
		}
		if (!steps)
			break;

		// Jump onto new color
		journey += steps;
		--color_counts[best_option];
		current = *(COLORS + ((color_to_index(current) + steps) % 6));

		// Empty out that color
		journey += 6 * color_counts[best_option];
		color_counts[best_option] = 0;
	}

	printf("%zu\n", journey);

	return 0;
}
