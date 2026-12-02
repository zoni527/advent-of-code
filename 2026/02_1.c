#include <stdio.h>
#include <unistd.h>
#include "../lib/libjv.h"

#define BUFLEN 4096

enum color {
	R,
	O,
	Y,
	G,
	B,
	V,
	UNKNOWN,
};

enum color	convert(char c)
{
	switch (c) {
		case 'r': return R;
		case 'o': return O;
		case 'y': return Y;
		case 'g': return G;
		case 'b': return B;
		case 'v': return V;
		default: return UNKNOWN;
	}
}

size_t	steps(char from, char to)
{
	int	distance = convert(to) - convert(from);

	if (distance == 0)
		return 6;
	if (distance < 0)
		return 6 + distance;

	return distance;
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

	char	current	= 'r';
	size_t	journey	= 0;

	for (size_t i = 0; i < line.len; ++i) {
		char	instruction = line.buf[i];

		journey += steps(current, instruction);
		current = instruction;
	}

	String	*output = i64ToString(journey);

	sPrintLine(output);

	sFreeBuf(&line);
	sDestroy(&output);

	return 0;
}
