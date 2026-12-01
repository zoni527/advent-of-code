#include "libjv.h"
#include <unistd.h>
#include <stdio.h>


static char	*sBuffer(size_t size);
static void	sTerminate(String *str);


ssize_t	svPrint(StringView sv)
{
	return write(STDOUT_FILENO, sv.buf, sv.len);
}


# define PRINTLINE_LEN_MAX 4096

ssize_t svPrintLine(StringView sv)
{
	char	buf[PRINTLINE_LEN_MAX];
	size_t	bytes;

	bytes = sv.len;
	if (sv.len >= PRINTLINE_LEN_MAX - 1)
		bytes = PRINTLINE_LEN_MAX - 1;

	if (bytes > 0)
		memcpy(buf, sv.buf, bytes);
	buf[bytes] = '\n';

	return write(STDOUT_FILENO, buf, bytes + 1);
}


ssize_t	sPrint(const String *str)
{
	return svPrint(sView(str));
}


ssize_t sPrintLine(const String *str)
{
	return svPrintLine(sView(str));
}


/**
 * Allocates room for size characters plus the null terminator.
 */
static char *sBuffer(size_t size)
{
	char	*buf = calloc(size + 1, sizeof(*buf));

	if (!buf) {
		fprintf(stderr, "ERROR: couldn't allocate string buffer\n");
		return NULL;
	}

	return buf;
}


/**
 * Restores the invariant buf[len] == '\0' after len has changed.
 * Strings with cap == 0 don't own their buffer (stackString, or empty),
 * so they are never written to; an empty one points at a static "".
 */
static void sTerminate(String *str)
{
	if (str->cap > 0)
		str->buf[str->len] = '\0';
	else if (str->len == 0)
		str->buf = "";
}


String *sEmpty(void)
{
	String	*empty_string = calloc(1, sizeof(*empty_string));

	if (!empty_string) {
		fprintf(stderr, "ERROR: couldn't allocate string buffer\n");
		return NULL;
	}

	sTerminate(empty_string);

	return empty_string;
}


String *sCopyTo(const String *src, String *dest)
{
	if (!src || !dest)
		return NULL;

	if (dest->cap < src->len)
		if (!sReserve(dest, src->len))
			return NULL;

	memcpy(dest->buf, src->buf, src->len);
	dest->len = src->len;
	sTerminate(dest);

	return dest;
}


String *sCopy(const String *str)
{
	String	*copy = sEmpty();

	if (!copy)
		return NULL;

	if (!sCopyTo(str, copy))
		return NULL;

	return copy;
}


static size_t jvStrlen(const char *str)
{
	if (!str)
		return 0;

	size_t	len = 0;

	while (*(str + len))
		++len;

	return len;
}


String *sCopyCStringTo(const char *src, String *dest)
{
	if (!src || !dest)
		return NULL;

	size_t	len = jvStrlen(src);

	if (len == 0) {
		dest->len = 0;
		sTerminate(dest);
		return dest;
	}

	if (dest->cap < len)
		if (!sReserve(dest, len))
			return NULL;

	memcpy(dest->buf, src, len);
	dest->len = len;
	sTerminate(dest);

	return dest;
}


String *sJoin(const String *s1, const String *s2)
{
	if (!s1 || !s2)
		return NULL;

	String	*joined = sEmpty();

	if (!joined)
		return NULL;


	if (!sReserve(joined, s1->len + s2->len)) {
		free(joined);
		return NULL;
	}

	if (!sAppend(joined, s1) || !sAppend(joined, s2)) {
		sDestroy(&joined);
		return NULL;
	}

	return joined;
}


String *sAppend(String *s1, const String *s2)
{
	if (!s1 || !s2)
		return s1;

	size_t	combined_len = s1->len + s2->len;

	if (combined_len > s1->cap) {
		size_t new_cap = s1->cap * 2;

		if (new_cap < combined_len)
			new_cap = combined_len;

		if (!sReserve(s1, new_cap))
			return NULL;
	}

	memcpy(s1->buf + s1->len, s2->buf, s2->len);
	s1->len = combined_len;
	sTerminate(s1);

	return s1;
}


String	*sReserve(String *str, size_t cap)
{
	if (!str)
		return NULL;

	if (str->cap >= cap)
		return str;

	char	*buf = sBuffer(cap);

	if (!buf)
		return NULL;

	if (str->buf) {
		memcpy(buf, str->buf, str->len);
		if (str->cap > 0)
			free(str->buf);
	}

	str->buf = buf;
	str->cap = cap;

	return str;
}


String *sResize(String *str, size_t len)
{
	if (!str)
		return NULL;

	if (len <= str->cap) {
		str->len = len;
		sTerminate(str);
		return str;
	}

	char	*buf = sBuffer(len);

	if (!buf)
		return NULL;

	size_t	bytes = (len < str->len) ? len : str->len;

	if (str->buf) {
		memcpy(buf, str->buf, bytes);
		if (str->cap > 0)
			free(str->buf);
	}

	str->buf = buf;
	str->cap = len;
	str->len = len;
	sTerminate(str);

	return str;
}


void sFreeBuf(String *str)
{
	if (!str)
		return;

	if (str->cap > 0)
		free(str->buf);
	str->buf = NULL;
	str->cap = 0;
	str->len = 0;
	sTerminate(str);
}


void sDestroy(String **ptr)
{
	if (!ptr)
		return;

	sFreeBuf(*ptr);
	free(*ptr);
	*ptr = NULL;
}


StringView sView(const String *str)
{
	if (!str)
		return (StringView){0};

	return (StringView){.len = str->len, .buf = str->buf};
}


StringView svSlice(const StringView sv, i64 start, i64 end)
{
	i64 s = (start < 0) ? (i64)sv.len + start : (i64)start;
	i64 e = (end < 0) ? (i64)sv.len + end : (i64)end;

	// Clamping start
	if (s < 0)
		s = 0;
	if (s > (i64)sv.len)
		s = (i64)sv.len;

	// Clamping end
	if (e < 0)
		e = 0;
	if (e > (i64)sv.len)
		e = (i64)sv.len;

	// Empty slice, no elements between indices
	if (s >= e)
		return(StringView){0};

	return (StringView){
		.buf = sv.buf + (size_t)s,
		.len = (size_t)(e - s)
	};
}


StringView svSliceFrom(const StringView sv, i64 start)
{
	return svSlice(sv, start, sv.len);
}


StringView sSlice(const String *str, i64 start, i64 end)
{
	if (!str || !str->buf)
		return (StringView){0};

	return svSlice(sView(str), start, end);
}


i32 sCompare(const String *s1, const String *s2)
{
	if (!s1 || !s2)
		return INT32_MIN;

	return svCompare(sView(s1), sView(s2));
}


i32 sCompareN(const String *s1, const String *s2, size_t n)
{
	if (!s1 || !s2)
		return INT32_MIN;

	return svCompareN(sView(s1), sView(s2), n);
}


i32 svCompare(StringView sv1, StringView sv2)
{
	size_t	min_len = (sv1.len < sv2.len) ? sv1.len : sv2.len;

	for (size_t i = 0; i < min_len; ++i)
		if (sv1.buf[i] != sv2.buf[i])
			return ((i32)(u8)sv1.buf[i] - (i32)(u8)sv2.buf[i]);

	if (sv1.len > sv2.len)
		return 1;
	if (sv1.len < sv2.len)
		return -1;

	return 0;
}


i32 svCompareN(StringView sv1, StringView sv2, size_t n)
{
	if (n == 0)
		return 0;

	size_t	i = 0;
	size_t	min_len = n;

	if (sv1.len < min_len)
		min_len = sv1.len;
	if (sv2.len < min_len)
		min_len = sv2.len;

	for (; i < min_len; ++i)
		if (sv1.buf[i] != sv2.buf[i])
			return ((i32)(u8)sv1.buf[i] - (i32)(u8)sv2.buf[i]);

	if (i == n)
		return 0;

	if (sv1.len > sv2.len)
		return 1;
	if (sv1.len < sv2.len)
		return -1;

	return 0;
}


String *i64IntoString(i64 num, String *str)
{
	size_t	num_len = i64DecimalDigits(num);
	i8		sign = 1;

	if (num < 0) {
		++num_len;
		sign = -1;
	}

	if (str->cap < num_len)
		if (!sResize(str, num_len))
			return NULL;

	if (num == 0) {
		str->buf[0] = '0';
		str->len = 1;
		sTerminate(str);

		return str;
	}

	for (size_t i = 0; i < num_len && num != 0; ++i) {
		i8	digit = (num % 10) * sign;

		str->buf[num_len - 1 - i] = '0' + digit;
		num /= 10;
	}
	if (sign == -1)
		str->buf[0] = '-';
	str->len = num_len;
	sTerminate(str);

	return str;
}


String *i64ToString(i64 num)
{
	String	*num_string = sEmpty();

	if (!num_string)
		return NULL;

	return i64IntoString(num, num_string);
}


# define IMPLEMENT_DIGITS_COUNTING_LOGIC \
	size_t	digits = 1; \
	while (1) { \
		num /= 10; \
		if (num == 0) \
			break; \
		++digits; \
	} \
	return digits;

size_t u64DecimalDigits(u64 num)
{
	IMPLEMENT_DIGITS_COUNTING_LOGIC
}


size_t i64DecimalDigits(i64 num)
{
	IMPLEMENT_DIGITS_COUNTING_LOGIC
}


bool svToI32(StringView sv, i32 *out)
{
	if (!out)
		return false;

	*out = INT32_MIN;

	if (sv.len == 0)
		return false;

	size_t	i = 0;

	// Whitespace skip
	while (i < sv.len &&
			(sv.buf[i] == ' ' || (sv.buf[i] >= 9 && sv.buf[i] <= 13)))
		++i;

	if (i >= sv.len)
		return false;

	i32	sign = 1;

	if (sv.buf[i] == '-' || sv.buf[i] == '+') {
		if (sv.buf[i] == '-')
			sign = -1;
		++i;
	}

	// Only sign character without digits
	if (i >= sv.len || sv.buf[i] < '0' || sv.buf[i] > '9')
		return false;

	i32	num = 0;

	while (i < sv.len && (sv.buf[i] >= '0' && sv.buf[i] <= '9')) {
		i32	digit = sv.buf[i] - '0';

		if (sign > 0) {
			if (num > (INT32_MAX - digit) / 10) {
				*out = INT32_MAX;
				return false;
			}
			num = 10 * num + digit;
		}
		if (sign < 0) {
			if (num < (INT32_MIN + digit) / 10)
				return false;
			num = 10 * num - digit;
		}
		++i;
	}

	*out = num;

	return true;
}


bool sToI32(const String *str, i32 *out)
{
	return svToI32(sView(str), out);
}


size_t svNumberStartIdx(StringView sv)
{
	size_t	idx = 0;

	while (idx < sv.len && (sv.buf[idx] < '0' || sv.buf[idx] > '9'))
		++idx;

	if (idx >= sv.len)
		return SV_NOT_FOUND;

	if (idx > 0 && (sv.buf[idx - 1] == '-' || sv.buf[idx - 1] == '+'))
		return (idx - 1);

	return idx;
}


size_t svNumberEndIdx(StringView sv)
{
	size_t	idx = svNumberStartIdx(sv);

	if (idx == SV_NOT_FOUND)
		return SV_NOT_FOUND;

	if (sv.buf[idx] == '-' || sv.buf[idx] == '+')
		++idx;

	while (idx < sv.len && sv.buf[idx] >= '0' && sv.buf[idx] <= '9')
		++idx;

	return idx;
}


size_t sNumberStartIdx(const String *str)
{
	return svNumberStartIdx(sView(str));
}


size_t sNumberEndIdx(const String *str)
{
	return svNumberEndIdx(sView(str));
}
