#include "libs/MSL/msl_02012aa4.h"

typedef char* MslVaList;
typedef unsigned int size_t;
typedef unsigned short wchar_t;
typedef long long intmax_t;
typedef size_t rsize_t;
typedef int ptrdiff_t;

#define MslGetAChar 0
#define MslUngetAChar 1
#define MslTestForError 2
#define MslEOF (-1)
#define bad_conversion 0xFF

extern const u16 data_0212b01c[];
extern const u8 data_0212af9c[];
extern const float data_0213cf90;
extern const float data_0213cf94;
extern const double data_0213cf98;
extern const char data_0213d1c4[], data_0213d1cc[], data_0213d1d4[], data_0213d1d8[];
extern const char data_0213d1dc[], data_0213d1e4[], data_0213d1ec[], data_0213d1f0[];

static inline int isspace(int c) { return (c < 0 || c >= 0x80) ? 0 : data_0212b01c[c] & 0x0100; }
static inline int isdigit(int c) { return (c < 0 || c >= 0x80) ? 0 : data_0212b01c[c] & 0x0008; }
static inline int isalpha(int c) { return (c < 0 || c >= 0x80) ? 0 : data_0212b01c[c] & 0x0001; }
static inline int isxdigit(int c) { return (c < 0 || c >= 0x80) ? 0 : data_0212b01c[c] & 0x0400; }
static inline int toupper(int c) { return (c < 0 || c >= 0x80) ? c : data_0212af9c[c]; }

/** Shared output state for the MSL formatted-output engine.
 * `position` counts the bytes emitted so far and never exceeds `size`, because
 * the write callback clips each request to the remaining capacity. */
typedef struct MslOutBuffer {
    char *buffer;
    u32 size;
    u32 position;
} MslOutBuffer;

/** Reader state for the MSL formatted-input engine. `input` is the current
 * cursor and `atEnd` records that the cursor reached the terminator. */
typedef struct MslInBuffer {
    const s8 *input;
    s32 atEnd;
} MslInBuffer;

/** Byte copy used throughout the MSL runtime (memcpy). */
extern void *func_020119a0(void *destination, const void *source, u32 length);

/** The MSL formatted-output engine; args points at the first variadic word.
 * The callback receives this module's output state, a byte range and returns
 * nonzero on success. */
extern s32 func_0201332c(s32 (*write)(MslOutBuffer *, const void *, u32),
                         MslOutBuffer *state, const char *format, void *args);

/** Character source callback shared by the formatted-input engine and the
 * integer converters. `operation` 0 reads the next byte, 1 pushes `character`
 * back, and 2 reports whether the cursor is at the terminator. */
typedef s32 (*MslReadFn)(void *context, s32 character, s32 operation);

/** The MSL formatted-input engine; args points at the first variadic word.
 * The trailing mode argument selects the scanner variant; vsscanf passes 0. */
extern s32 func_020142c4(MslReadFn read, void *state, const s8 *format,
                         s8 *args, s32 mode);

/** Character/seek callback used by the MSL scanner and integer converters. */
s32 func_02015018(void *context, s32 character, s32 operation);

/** Bounded write callback: append `length` bytes from `source` to the state's
 * buffer, clipping to the remaining capacity, then advance the position.
 * Returns 1 unconditionally, because the formatter only needs to know that the
 * sink accepted the request; the null-buffer guard lives in func_02013b94.
 * Evidence: the formatter calls this with the state and a byte range, and every
 * path returns the constant 1. */
s32 func_02013b50(MslOutBuffer *state, const void *source, u32 length)
{
    if (state->position + length > state->size)
        length = state->size - state->position;
    func_020119a0(state->buffer + state->position, source, length);
    state->position += length;
    return 1;
}

/** vsnprintf core: format into `buffer`, always NUL-terminating when the buffer
 * is non-null and `size` permits (an exactly full buffer keeps its last byte
 * for the terminator). Returns the formatter's result, which may exceed `size`.
 * Evidence: func_02013bfc forwards size -1, while func_02013c14/func_02013c3c
 * share this argument layout and clamp behaviour. */
s32 func_02013b94(char *buffer, u32 size, const char *format, void *args)
{
    MslOutBuffer state;
    s32 result;

    state.buffer = buffer;
    state.size = size;
    state.position = 0;
    result = func_0201332c(func_02013b50, &state, format, args);

    if (buffer != 0) {
        if (result < size)
            buffer[result] = 0;
        else if (size != 0)
            *(buffer + size - 1) = 0;
    }
    return result;
}

/** vsprintf: format with no size limit.
 * Evidence: tail-calls func_02013b94 with size -1, the MSL vsnprintf contract. */
s32 func_02013bfc(char *buffer, const char *format, void *args)
{
    return func_02013b94(buffer, -1, format, args);
}

/** snprintf: bounded formatted output.
 * The pushed register block and rounded address of the last named argument
 * identify the standard AAPCS varargs prologue used by MSL. */
s32 func_02013c14(char *buffer, u32 size, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_02013b94(buffer, size, format, args);
}

/** sprintf: unbounded formatted output.
 * Evidence: same varargs prologue as snprintf, with size forced to -1. */
s32 func_02013c3c(char *buffer, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_02013b94(buffer, -1, format, args);
}

/** Parses a floating-point number through the scanner callback. */

#define final_state(scan_state) (scan_state & (2048 | 4096))
#define success(scan_state) (scan_state & 3628)
#define hex_success(count, scan_state) (count-1 > 2 && scan_state & (398))
#define fetch() (count++, (*ReadProc)(ReadProcArg, 0, MslGetAChar))
#define unfetch(c) (*ReadProc)(ReadProcArg, c, MslUngetAChar)
#define SHRT_MAX 0x7FFF
#define SHRT_MIN (~SHRT_MAX)
typedef struct MslScanDecimal {
    char sign;
    short exponent;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} MslScanDecimal;
extern double func_0201c870(const MslScanDecimal *d);
extern double func_020117d8(const s8 *s);
extern double _dadd(double left, double right);
#define MslInfinity (data_0213cf90)
#define HUGE_VAL (data_0213cf98)
#define LDBL_MAX 1.7976931348623157e308
#define LDBL_MIN 2.2250738585072014e-308

long double func_02015504(int max_width, s32 (*ReadProc)(void *, s32, s32), void *ReadProcArg, s32 *chars_scanned, s32 *overflow) {
	int scan_state = 1;
	int hex_scan_state	= 0;
	int count = 0;
	int spaces = 0;
	int c;
	MslScanDecimal d = {0, 0, 0, {0, {0}}};
	int sig_negative = 0;
	int exp_negative = 0;
	long exp_value = 0;
	int exp_adjust = 0;
	register long double result = 0.0;
	int sign_detected	= 0;
	int radix_marker = '.';
	
	unsigned char*	chptr;
	unsigned char	mantissa[8];
	unsigned mantissa_digits;
	unsigned long exponent = 0;

	int ui;
	unsigned char uch, uch1;
	int NibbleIndex;
	int expsign = 0; 
	int exp_digits = 0; 
	unsigned intdigits = 0;

	*overflow = 0;
	c = fetch();
	
	while (count <= max_width && c != -1 && !final_state(scan_state)) {
		switch (scan_state) {
			case 1:
				if (isspace(c)) {
					c = fetch();
					count--;
					spaces++;
					break;
				}

				switch(toupper(c)) {
					case '-':
						sig_negative = 1;
						
					case '+':
						c = fetch();
						sign_detected = 1;
						break;
					case 'I':
						c = fetch();
						scan_state = 16384;
						break;
						
					case 'N':
						c = fetch();
						scan_state = 8192;
						break;
				
					default:
						scan_state = 2;
						break;
				}
				break;

			case 16384: {
				int i = 1;
				s8 model[] = "INFINITY";

				while((i < 8) && (toupper(c) == model[i])) {
					i++;
					c = fetch();
				}

				if((i == 3) || (i == 8)) {
					if (sig_negative) {
						result = -MslInfinity;
					}
					else {
						result = MslInfinity;
					}

					*chars_scanned = spaces + i + sign_detected;
					return result;
				}
				else {
					scan_state = 4096;
				}

				break;
			}
			
			case 8192: {
				int i = 1, j = 0;
				s8 model[] = "NAN(";
				s8 nan_arg[32] = "";
				while((i < 4) && (toupper(c) == model[i])) {
					i++;
					c = fetch();
				}

				if ((i == 3) || (i == 4)) {
					if (i == 4) {
						while((j < 32) && (isdigit(c) || isalpha(c) || (c == radix_marker))) {
							nan_arg[j++] = (char)c;
							c = fetch();
						}

						if (c != ')') {
							scan_state = 4096;
							break;
						}
						else {
							j++;
						}
					}
					nan_arg[j] = '\0';
						
					if (sig_negative) {
						result = _dadd(0.0, func_020117d8(nan_arg));
					}
					else {
						result = func_020117d8(nan_arg);
					}

					*chars_scanned = spaces + i + j + sign_detected;
					return result;
				}
				else {
					scan_state = 4096;
				}
				break;
			}

			case 2:
				if (c == radix_marker) {
					scan_state = 16;
					c = fetch();
					break;
				}
				if (!isdigit(c)) {
					scan_state = 4096;
					break;
				}

				if (c == '0') {
					c = fetch();
					if (toupper(c) == 'X') {
						scan_state = 32768;
						hex_scan_state = 1;
					}
					else {
						scan_state = 4;
					}
					break;
				}

				scan_state = 8;
				break;
			
			case 4:
				if (c == '0') {
					c = fetch();
					
					break;
				}
				scan_state = 8;
				break;
			
			case 8:
				if (!isdigit(c)) {
					if (c == radix_marker) {
						scan_state = 32;
						c = fetch();
					}
					else {
						scan_state = 64;
					}
					break;
				}
				if (d.sig.length < 20) {
					d.sig.text[d.sig.length++] = (unsigned char)c;
				}
				else {
					exp_adjust++;
				}

				c = fetch();
				break;
			
			case 16:
				if (!isdigit(c)) {
					scan_state = 4096;
					break;
				}

				scan_state = 32;
				break;
			
			case 32:
				if (!isdigit(c)) {
					scan_state = 64;
					break;
				}

				if (d.sig.length < 20) {
					if ( c != '0' || d.sig.length) {
						d.sig.text[d.sig.length++] = (unsigned char)c;
					}

					exp_adjust--;
				}
				c = fetch();
				break;
			
			case 64:
				if (toupper(c) == 'E') {
					scan_state = 128;
					c = fetch();
					break;
				}
				scan_state = 2048;
				break;
			
			case 128:
				if (c == '+') {
					c = fetch();
				}
				else if (c == '-') {
					c = fetch();
					exp_negative = 1;
				}

				scan_state = 256;
				break;
					
			case 256:
				if (!isdigit(c)) {
					scan_state = 4096;
					break;
				}

				if (c == '0') {
					scan_state = 512;
					c = fetch();
					break;
				}

				scan_state = 1024;
				break;
			
			case 512:
				if (c == '0') {
					c = fetch();
					break;
				}

				scan_state = 1024;
				break;
			
			case 1024:
				if (!isdigit(c)) {
					scan_state = 2048;
					break;
				}

				exp_value = exp_value*10 + (c - '0');
				if (exp_value > SHRT_MAX) {
					*overflow = 1;
				}

				c = fetch();
				break;

		
			case 32768: {
				switch(hex_scan_state) {
					case 1:
						__builtin__clear(mantissa, sizeof(mantissa));
						chptr			= mantissa;
						mantissa_digits = (53 + 3) / 4;
						intdigits		= 0;
						NibbleIndex		= 0;
						hex_scan_state = 2;
						c = fetch();
						break;
					
					case 2:
						if (c == '0') {
							c = fetch();
							break;
						}

						hex_scan_state = 4;						
						break;
					
					case 4: 
						if (!isxdigit(c)) {
							if (c == radix_marker) {
								hex_scan_state = 8;
								c = fetch();
							}

							else {
								hex_scan_state = 16;
							}
							break;
						}


						if (intdigits < mantissa_digits) {
							intdigits++;
							uch = *(chptr + NibbleIndex / 2);

							ui = toupper(c);
							if (ui >= 'A') {
								ui = ui - 'A' + 10;
							}
							else {
								ui -= '0';
							}

							uch1 = (unsigned char)ui;

							if ((NibbleIndex % 2) != 0) {
								uch |= uch1;
							}
							else {
								uch |= (unsigned char)(uch1 << 4);
							}

							*(chptr + NibbleIndex++ / 2) = uch;
							c = fetch();
						}

						else {
							c = fetch();
						}

						break;
					
					case 8:
						if (!isxdigit(c)) {
							hex_scan_state = 16;
							break;
						}

						if (intdigits < mantissa_digits) {
							uch = *(chptr + NibbleIndex / 2);
							ui = toupper(c);

							if (ui >= 'A') {
								ui = ui - 'A' + 10;
							}
							else {
								ui -= '0';
							}

							uch1 = (unsigned char)ui;

							if ((NibbleIndex % 2) != 0) {
								uch |= uch1;
							}
							else {
								uch |= (unsigned char)(uch1 << 4);
							}

							*(chptr + NibbleIndex++ / 2) = uch;
							c = fetch();
						}
						else {
							c = fetch();
						}
						break;

					case 16:
						if (toupper(c) == 'P') {
							hex_scan_state = 32;
							exp_digits++;
							c = fetch();
						}
						else {
							scan_state = 2048;
						}

						break;
							
					case 32:		
						exp_digits++;
						if (c == '-') {
							expsign = 1;
						}
						else if (c != '+') {
							c = unfetch(c);
							count--;
							exp_digits--;
						}

						hex_scan_state = 64;
						c = fetch();
						break;
							
					case 64:
						if (!isdigit(c)) {
							scan_state = 4096;
							break;
						}

						if (c == '0') {
							exp_digits++;
							hex_scan_state = 128;
							c = fetch();
							break;
						}

						hex_scan_state = 256;
						break;

					case 128:
						if (c == '0') {
							c = fetch();
							break;
						}

						hex_scan_state = 256;
						break;
											
					case 256:
						if (!isdigit(c)) {
							scan_state = 2048;
							break;
						}

						exponent = exponent * 10 + (c - '0');

						if (exp_value > SHRT_MAX) {
							*overflow = 1;
						}

						exp_digits++;
						c = fetch();
						
						break;
						
					}
			}
			break;
		}
	}
	
	if (scan_state != 32768 ? !success(scan_state) : !hex_success(count, hex_scan_state)) {
		count = 0;
		*chars_scanned = 0;
	}
	else {
		count--;
		*chars_scanned = count + spaces;
	}
	
	unfetch(c);

	if (hex_scan_state == 0) {
		if (exp_negative) {
			exp_value = -exp_value;
		}

		{
			int n = d.sig.length;
			unsigned char* p = &d.sig.text[n];
			
			while (n-- && *--p == '0') {
				exp_adjust++;
			}
			
			d.sig.length = (unsigned char)(n + 1);
			
			if (d.sig.length == 0) {
				d.sig.text[d.sig.length++] = '0';
			}
		}
		
		exp_value += exp_adjust;
		
		if (exp_value < SHRT_MIN || exp_value > SHRT_MAX) {
			*overflow = 1;
		}
		
		if (*overflow) {
			if (exp_negative) {
				return 0.0;
			}
			else {
				return sig_negative ? _dadd(0.0, HUGE_VAL) : HUGE_VAL;
			}
		}
		
		d.exponent = (short) exp_value;
		
		result = func_0201c870(&d);
		
		if (result != 0.0 && result < LDBL_MIN) {
			*overflow = 1;
		}
		else if (result > LDBL_MAX) {
			*overflow = 1;
			result	  = HUGE_VAL;
		} 
		
		if (sig_negative && success(scan_state)) {
			result = _dadd(0.0, result);
		}
		
		return result;
	}
	else {
		unsigned mantissa_bit, dbl_bit;
		unsigned one_bit;
		long double dbl_bits_storage;
		unsigned char *dbl_bits = (unsigned char *) &dbl_bits_storage;

		if (expsign) {
			exponent = -exponent;
		}

		exponent += intdigits*4;
		
		one_bit = 0;
		while (one_bit < 4 && !(mantissa[0] & (0x80 >> one_bit))) {
			one_bit++;
			exponent--;
		}

		exponent--;

		if (1) {
			one_bit++;
		}

		if (one_bit) {
			unsigned char carry = 0;
			for (chptr = mantissa+sizeof(mantissa)-1; chptr >= mantissa; chptr--) {
				unsigned char a = *chptr;
				*chptr = (unsigned char)((a << one_bit) | carry);
				carry = (unsigned char)(a >> (8 - one_bit));
			}
		}
		
		__builtin__clear(dbl_bits, sizeof(dbl_bits_storage));
		dbl_bit = (64 - 52);
		
		for (mantissa_bit = 0; mantissa_bit < 52; mantissa_bit += 8) {
			unsigned char ui = mantissa[mantissa_bit >> 3];
			int halfbits;

			if (mantissa_bit + 8 > 52) {
				ui &= 0xff << (52 - mantissa_bit);
			}
			
			halfbits = (dbl_bit & 7);
			dbl_bits[dbl_bit>>3] |= (unsigned char)(ui >> halfbits);
			dbl_bit += 8;
			dbl_bits[dbl_bit>>3] |= (unsigned char)(ui << (8 - halfbits));
		}

		exponent += 1024-1;

		if ((exponent & ~(1024 * 2 - 1))) {
			*overflow = 1;
			return 0.0;
		}

		exponent <<= 32 - 11;
		
		dbl_bits[0] |= exponent >> 25;

		if (11 > 7) {
			dbl_bits[1] |= exponent >> 17;
		}

		if (11 > 15) {
			dbl_bits[2] |= exponent >> 9;
		}

		if (11 > 23) {
			dbl_bits[3] |= exponent >> 1;
		}
	
		if (sig_negative) {
			dbl_bits[0] |= 0x80;
		}

		{
			int i;
			for (i = 0; i < 4; i++) {
				unsigned char t = dbl_bits[i];
				dbl_bits[i] = dbl_bits[7 - i];
				dbl_bits[7 - i] = t;
			}
		}
		result = *(long double *)dbl_bits;
		
		return result;
	}
}

/** Parses a scanf conversion into scan_format. */
typedef unsigned char char_map[32];
typedef struct {
    unsigned char suppress_assignment;
    unsigned char field_width_specified;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    char_map char_set;
} scan_format;
enum scan_argument_options {
    sf_normal_argument,
    sf_char_argument,
    sf_short_argument,
    sf_long_argument,
    sf_intmax_argument,
    sf_size_t_argument,
    sf_ptrdiff_argument,
    sf_long_long_argument,
    sf_double_argument,
    sf_long_double_argument,
    sf_wchar_argument
};
#define set_char_map(map, ch) map[(unsigned char)ch >> 3] |= (1 << (ch & 7))
#define tst_char_map(map, ch) (map[(unsigned char)ch >> 3] & (1 << (ch & 7)))

#define va_arg_int(a) (*(int *)((a) += 4, (a) - 4))
#define va_arg_uint(a) (*(unsigned int *)((a) += 4, (a) - 4))
#define va_arg_ptr(a) (*(void **)((a) += 4, (a) - 4))
#define va_arg_dbl(a) (*(double *)((a) += 8, (a) - 8))
#define va_arg_ldbl(a) (*(long double *)((a) += 8, (a) - 8))
#define __GetAChar 0
#define __UngetAChar 1
#define __TestForError 2
#define EOF -1
extern const float data_0213cf94;
extern const scan_format data_0212b11c;
extern long double func_02015504(int max_width, s32 (*ReadProc)(void *, s32, s32), void *ReadProcArg, s32 *chars_scanned, s32 *overflow);
extern u32 func_02016750(s32 base, s32 limit, MslReadFn read, void *context, s32 *scanned, s32 *negative, s32 *overflow);
extern u64 func_02016b38(s32 base, s32 limit, MslReadFn read, void *context, s32 *scanned, s32 *negative, s32 *overflow);
extern s32 func_020118a4(wchar_t *dest, const char *src, u32 num);

#define va_arg_int(a) (*(int *)((a) += 4, (a) - 4))
#define va_arg_uint(a) (*(unsigned int *)((a) += 4, (a) - 4))
#define va_arg_ptr(a) (*(void **)((a) += 4, (a) - 4))
#define va_arg_dbl(a) (*(double *)((a) += 8, (a) - 8))
#define va_arg_ldbl(a) (*(long double *)((a) += 8, (a) - 8))

const s8 *func_02013dcc(const s8 *format_string, scan_format *format) {
    const s8 *s = format_string;
    int c;
    int flag_found, invert;
    scan_format f = data_0212b11c;

    if (((c = (signed char)*++s) == '%')) {
        f.conversion_char = c;
        *format = f;
        return (s + 1);
    }
    if (c == '*') {
        f.suppress_assignment = 1;
        c = *++s;
    }

    if (((c < 0 || c >= 128) ? 0 : data_0212b01c[c] & 8)) {
        f.field_width = 0;

        do {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        } while (((c < 0 || c >= 128) ? 0 : data_0212b01c[c] & 8));

        if (f.field_width == 0) {
            f.conversion_char = 0xFF;
            *format = f;
            return (s + 1);
        }

        f.field_width_specified = 1;
    }

    flag_found = 1;

    switch (c) {
    case 'h':
        f.argument_options = sf_short_argument;

        if (s[1] == 'h') {
            f.argument_options = sf_char_argument;
            c = *++s;
        }

        break;
    case 'l':
        f.argument_options = sf_long_argument;

        if (s[1] == 'l') {
            f.argument_options = sf_long_long_argument;
            c = *++s;
        }

        break;
    case 'L':
        f.argument_options = sf_long_double_argument;
        break;

    case 'j':
        f.argument_options = sf_intmax_argument;
        break;
    case 'z':
        f.argument_options = sf_size_t_argument;
        break;
    case 't':
        f.argument_options = sf_ptrdiff_argument;
        break;
    default:
        flag_found = 0;
    }

    if (flag_found) {
        c = *++s;
    }

    f.conversion_char = c;

    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (f.argument_options == sf_long_double_argument) {
            f.conversion_char = 0xFF;
            break;
        }

        break;

    case 'a':
    case 'A':
    case 'f':
    case 'F':
    case 'e':
    case 'E':
    case 'g':
    case 'G':
        if (f.argument_options == sf_char_argument || f.argument_options == sf_short_argument || f.argument_options == sf_intmax_argument ||
            f.argument_options == sf_size_t_argument || f.argument_options == sf_ptrdiff_argument || f.argument_options == sf_long_long_argument) {
            f.conversion_char = 0xFF;
            break;
        }

        if (f.argument_options == sf_long_argument) {
            f.argument_options = sf_double_argument;
        }

        break;

    case 'p':
        f.argument_options = sf_long_argument;
        f.conversion_char = 'x';
        break;

    case 'c':
        if (f.argument_options == sf_long_argument) {
            f.argument_options = sf_wchar_argument;
        } else {
            if (f.argument_options != sf_normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        break;

    case 's':
        if (f.argument_options == sf_long_argument) {
            f.argument_options = sf_wchar_argument;
        } else {
            if (f.argument_options != sf_normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        {
            int i;
            unsigned char* p;

            for (i = sizeof(f.char_set), p = f.char_set; i; --i) {
                *p++ = 0xFF;
            }

            f.char_set[1] = 0xC1;
            f.char_set[4] = 0xFE;
        }

        break;

    case 'n':
        break;

    case '[':
        if (f.argument_options == sf_long_argument) {
            f.argument_options = sf_wchar_argument;
        } else {
            if (f.argument_options != sf_normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        c = *++s;
        invert = 0;

        if (c == '^') {
            invert = 1;
            c = *++s;
        }

        if (c == ']') {
            set_char_map(f.char_set, ']');
            c = *++s;
        }

        while (c && c != ']') {
            int d;
            set_char_map(f.char_set, c);

            if (*(s + 1) == '-' && (d = *(s + 2)) != 0 && d != ']') {
                while (++c <= d) {
                    set_char_map(f.char_set, c);
                }

                c = *(s += 3);
            } else {
                c = *++s;
            }
        }

        if (!c) {
            f.conversion_char = 0xFF;
            break;
        }

        if (invert) {
            int i;
            unsigned char* p;

            for (i = sizeof(f.char_set), p = f.char_set; i; --i, ++p) {
                *p = ~*p;
            }

            break;
        }

        break;

    default:
        f.conversion_char = 0xFF;
        break;
    }

    *format = f;
    return (s + 1);
}


s32 func_020142c4(s32 (*ReadProc)(void *, s32, s32), void *ReadProcArg, const s8 *format_str, s8 *arg, s32 is_secure) {
    int num_chars, chars_read, items_assigned, conversions;
    int base, negative, overflow;
    int rval;
    const s8 *format_ptr;
    s8 format_char;
    s8 c;
    scan_format format;
    long long_num;
    unsigned long u_long_num;
    long long long_long_num = 0;
    unsigned long long u_long_long_num;
    long double long_double_num;
    s8* arg_ptr;
    int elem_valid;
    size_t elem_maxsize;
    int match_failure = 0;
    int terminate = 0;

    format_ptr = format_str;
    chars_read = 0;
    items_assigned = 0;
    conversions = 0;

    while (!terminate && (format_char = *format_ptr) != 0) {
        if (isspace(format_char)) {
            do {
                format_char = *++format_ptr;
            } while (isspace(format_char));

            if (!match_failure) {
                while (isspace(c = (*ReadProc)(ReadProcArg, 0, MslGetAChar))) {
                    ++chars_read;
                }

                (*ReadProc)(ReadProcArg, c, MslUngetAChar);
            }
            continue;
        }

        if ((format_char != '%') && (!match_failure)) {
            if ((c = (*ReadProc)(ReadProcArg, 0, MslGetAChar)) != (unsigned char)format_char) {
                (*ReadProc)(ReadProcArg, c, MslUngetAChar);
                if (!is_secure) {
                    goto exit;
                } else {
                    match_failure = 1;
                    ++format_ptr;
                    continue;
                }
            }

            ++chars_read;
            ++format_ptr;

            continue;
        }

        format_ptr = func_02013dcc(format_ptr, &format);
        if (!format.suppress_assignment && format.conversion_char != '%') {
            arg_ptr = va_arg_ptr(arg);
        } else {
            arg_ptr = 0;
        }

        if ((format.conversion_char != 'n') && (!match_failure) && (*ReadProc)(ReadProcArg, 0, MslTestForError)) {
            if (!is_secure) {
                goto exit;
            } else {
                match_failure = 1;
            }
        }

        switch (format.conversion_char) {
        case 'd':
            base = 10;
            goto signed_int;

        case 'i':
            base = 0;

        signed_int:
            if (match_failure) {
                long_num = 0;
                long_long_num = 0;
            } else {
                if ((format.argument_options == sf_long_long_argument) || (format.argument_options == sf_intmax_argument)) {
                    u_long_long_num = func_02016b38(base, format.field_width, ReadProc, ReadProcArg, &num_chars, &negative, &overflow);
                } else {
                    u_long_num = func_02016750(base, format.field_width, ReadProc, ReadProcArg, &num_chars, &negative, &overflow);
                }

                if (!num_chars) {
                    if (!is_secure) {
                        goto exit;
                    } else {
                        match_failure = 1;
                        long_num = 0;
                        long_long_num = 0;
                        goto signed_int_assign;
                    }
                }

                chars_read += num_chars;

                if ((format.argument_options == sf_long_long_argument) || (format.argument_options == sf_intmax_argument)) {
                    long_long_num = (negative ? -u_long_long_num : u_long_long_num);
                } else {
                    long_num = (negative ? -u_long_num : u_long_num);
                }
            }

        signed_int_assign:
            if (arg_ptr) {
                switch (format.argument_options) {
                case sf_normal_argument:
                    *(int*)arg_ptr = long_num;
                    break;
                case sf_char_argument:
                    *(signed char*)arg_ptr = long_num;
                    break;
                case sf_short_argument:
                    *(short*)arg_ptr = long_num;
                    break;
                case sf_long_argument:
                    *(long*)arg_ptr = long_num;
                    break;
                case sf_intmax_argument:
                    *(intmax_t*)arg_ptr = long_long_num;
                    break;
                case sf_size_t_argument:
                    *(size_t*)arg_ptr = long_num;
                    break;
                case sf_ptrdiff_argument:
                    *(ptrdiff_t*)arg_ptr = long_num;
                    break;
                case sf_long_long_argument:
                    *(long long*)arg_ptr = long_long_num;
                    break;
                }
                if (!match_failure) {
                    ++items_assigned;
                }
            }

            ++conversions;
            break;

        case 'o':
            base = 8;
            goto unsigned_int;

        case 'u':
            base = 10;
            goto unsigned_int;

        case 'x':
        case 'X':
            base = 16;

        unsigned_int:

            if (match_failure) {
                u_long_num = 0;
                u_long_long_num = 0;
            } else {
                if ((format.argument_options == sf_long_long_argument) || (format.argument_options == sf_intmax_argument)) {
                    u_long_long_num = func_02016b38(base, format.field_width, ReadProc, ReadProcArg, &num_chars, &negative, &overflow);
                } else {
                    u_long_num = func_02016750(base, format.field_width, ReadProc, ReadProcArg, &num_chars, &negative, &overflow);
                }

                if (!num_chars) {
                    if (!is_secure) {
                        goto exit;
                    } else {
                        match_failure = 1;
                        u_long_num = 0;
                        u_long_long_num = 0;
                        goto unsigned_int_assign;
                    }
                }

                chars_read += num_chars;

                if (negative)
                    if (format.argument_options == sf_long_long_argument)
                        u_long_long_num = -u_long_long_num;
                    else

                        u_long_num = -u_long_num;
            }

        unsigned_int_assign:
            if (arg_ptr) {
                switch (format.argument_options) {
                case sf_normal_argument:
                    *(unsigned int*)arg_ptr = u_long_num;
                    break;
                case sf_char_argument:
                    *(unsigned char*)arg_ptr = u_long_num;
                    break;
                case sf_short_argument:
                    *(unsigned short*)arg_ptr = u_long_num;
                    break;
                case sf_long_argument:
                    *(unsigned long*)arg_ptr = u_long_num;
                    break;
                case sf_intmax_argument:
                    *(intmax_t*)arg_ptr = u_long_long_num;
                    break;
                case sf_size_t_argument:
                    *(size_t*)arg_ptr = u_long_num;
                    break;
                case sf_ptrdiff_argument:
                    *(ptrdiff_t*)arg_ptr = u_long_num;
                    break;
                case sf_long_long_argument:
                    *(unsigned long long*)arg_ptr = u_long_long_num;
                    break;
                }

                if (!match_failure) {
                    ++items_assigned;
                }
            }

            ++conversions;

            break;

        case 'a':
        case 'A':
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        flt:
            if (match_failure) {
                long_double_num = data_0213cf94;
            } else {
                long_double_num = func_02015504(format.field_width, ReadProc, ReadProcArg, &num_chars, &overflow);

                if (!num_chars) {
                    if (!is_secure) {
                        goto exit;
                    } else {
                        match_failure = 1;
                        long_double_num = data_0213cf94;
                        goto assign_float;
                    }
                }

                chars_read += num_chars;
            }

        assign_float:
            if (arg_ptr) {
                switch (format.argument_options) {
                case sf_normal_argument:
                    *(float*)arg_ptr = long_double_num;
                    break;
                case sf_double_argument:
                    *(double*)arg_ptr = long_double_num;
                    break;
                case sf_long_double_argument:
                    *(long double*)arg_ptr = long_double_num;
                    break;
                }

                if (!match_failure) {
                    ++items_assigned;
                }
            }

            ++conversions;

            break;
        case 'c':
            if (!format.field_width_specified) {
                format.field_width = 1;
            }

            if (arg_ptr) {
                if (is_secure) {
                    elem_valid = 1;
                    elem_maxsize = va_arg_uint(arg);
                }

                num_chars = 0;

                if (match_failure) {
                    if (elem_maxsize > 0) {
                        *arg_ptr = 0;
                    }
                    continue;
                } else {
                    s8* arg_start = arg_ptr;
                    while (format.field_width-- && (!is_secure || ((elem_valid = (elem_maxsize > num_chars)) != 0)) &&
                           ((rval = ((*ReadProc)(ReadProcArg, 0, MslGetAChar))) != MslEOF)) {
                        c = rval;
                        if (format.argument_options == sf_wchar_argument) {
                            func_020118a4(((wchar_t*)arg_ptr), (char*)(&c), 1);
                            arg_ptr++;
                        } else {
                            *arg_ptr++ = c;
                        }
                        ++num_chars;
                    }

                    c = rval;
                    if (!num_chars || (is_secure && !elem_valid)) {
                        if (!is_secure) {
                            goto exit;
                        } else {
                            match_failure = 1;
                            if (elem_maxsize > 0) {
                                *arg_start = 0;
                            }
                            continue;
                        }
                    }

                    chars_read += num_chars;
                    ++items_assigned;
                }
            } else {
                num_chars = 0;

                while (format.field_width-- && ((rval = ((*ReadProc)(ReadProcArg, 0, MslGetAChar))) != MslEOF)) {
                    c = rval;
                    ++num_chars;
                }
                c = rval;
                if (!num_chars) {
                    goto exit;
                }
            }

            ++conversions;
            break;

        case '%':
            if (match_failure) {
                continue;
            } else {
                while (isspace(c = (*ReadProc)(ReadProcArg, 0, MslGetAChar)))
                    ++chars_read;

                if (c != '%') {
                    (*ReadProc)(ReadProcArg, c, MslUngetAChar);
                    if (!is_secure) {
                        goto exit;
                    } else {
                        match_failure = 1;
                        continue;
                    }
                }

                ++chars_read;
            }
            break;

        case 's':
            if (!match_failure) {
                c = (*ReadProc)(ReadProcArg, 0, MslGetAChar);
                while (isspace(c)) {
                    ++chars_read;
                    c = (*ReadProc)(ReadProcArg, 0, MslGetAChar);
                }

                (*ReadProc)(ReadProcArg, c, MslUngetAChar);
            }
        case '[':
            if (arg_ptr) {
                if (is_secure) {
                    elem_valid = 1;
                    elem_maxsize = va_arg_uint(arg) - 1;
                }

                num_chars = 0;

                if (match_failure) {
                    if (elem_maxsize > 0) {
                        *arg_ptr = 0;
                    }
                    continue;
                } else {
                    s8* arg_start = arg_ptr;

                    while (format.field_width-- && (!is_secure || ((elem_valid = (elem_maxsize >= num_chars)) != 0)) &&
                           ((rval = ((*ReadProc)(ReadProcArg, 0, MslGetAChar))) != MslEOF)) {
                        c = rval;

                        if (!tst_char_map(format.char_set, c)) {
                            break;
                        }

                        if (format.argument_options == sf_wchar_argument) {
                            func_020118a4(((wchar_t*)arg_ptr), (char*)&c, 1);
                            arg_ptr = (s8*)((wchar_t*)arg_ptr + 1);
                        } else {
                            *arg_ptr++ = c;
                        }
                        ++num_chars;
                    }
                    c = rval;

                    if (!num_chars || (is_secure && !elem_valid)) {
                        (*ReadProc)(ReadProcArg, c, MslUngetAChar);
                        if (!is_secure) {
                            goto exit;
                        } else {
                            match_failure = 1;
                            if (elem_maxsize > 0) {
                                *arg_start = 0;
                            }
                            continue;
                        }
                    }

                    chars_read += num_chars;

                    if (format.argument_options == sf_wchar_argument) {
                        *(wchar_t*)arg_ptr = L'\0';
                    } else {
                        *arg_ptr = 0;
                    }

                    ++items_assigned;
                }
            } else {
                num_chars = 0;

                while (format.field_width-- && ((rval = ((*ReadProc)(ReadProcArg, 0, MslGetAChar))) != MslEOF)) {
                    c = rval;
                    if (!tst_char_map(format.char_set, c)) {
                        break;
                    }

                    ++num_chars;
                }
                c = rval;

                if (!num_chars) {
                    (*ReadProc)(ReadProcArg, c, MslUngetAChar);
                    break;
                }
                chars_read += num_chars;
            }

            if (format.field_width >= 0) {
                (*ReadProc)(ReadProcArg, c, MslUngetAChar);
            }

            ++conversions;
            break;

        case 'n':
            if (arg_ptr) {
                switch (format.argument_options) {
                case sf_normal_argument:
                    *(int*)arg_ptr = chars_read;
                    break;
                case sf_short_argument:
                    *(short*)arg_ptr = chars_read;
                    break;
                case sf_long_argument:
                    *(long*)arg_ptr = chars_read;
                    break;
                case sf_char_argument:
                    *(s8*)arg_ptr = chars_read;
                    break;
                case sf_long_long_argument:
                    *(long long*)arg_ptr = chars_read;
                    break;
                }
            }

            continue;

        case bad_conversion:
        default:
            goto exit;
        }
    }

exit:

    if ((*ReadProc)(ReadProcArg, 0, MslTestForError) && conversions == 0) {
        return MslEOF;
    }

    return items_assigned;
}


/** vsscanf core: scan `input` according to `format` and store the converted
 * values through `args`. Returns -1 for a null or empty input, like MSL.
 * Evidence: func_020150f0 forwards its varargs here, and every caller passes a
 * string to scan rather than a stream. */
s32 func_0201509c(const s8 *input, const char *format, void *args)
{
    MslInBuffer state;

    state.input = input;
    if (input == 0 || *input == 0)
        return -1;
    state.atEnd = 0;
    return func_020142c4(func_02015018, &state, (const s8 *)format, (s8 *)args, 0);
}

/** sscanf: formatted input from a string.
 * Evidence: forwards the caller's format and varargs to func_0201509c, whose
 * first check rejects a null or empty input string before scanning. */
s32 func_020150f0(const s8 *input, const char *format, ...)
{
    void *args = (void *)(((u32)&format & ~3u) + sizeof(format));
    return func_0201509c(input, format, args);
}

/** strlen: count bytes up to, but not including, the NUL terminator. */
s32 func_02015118(const char *string)
{
    const s8 *cursor = (const s8 *)string;
    s32 length = -1;
    do {
        length++;
    } while (*cursor++ != 0);
    return length;
}

/** strncpy: copy at most `count` bytes from `source` to `destination`.
 * The NUL terminator is copied when it occurs within `count`; otherwise the
 * rest of the destination range is zero-filled. Returns `destination`.
 * Evidence: the byte-at-a-time copy-then-pad sequence is the Standard C
 * contract, and the padding loop writes exactly the remaining count. */
s8 *func_020151fc(s8 *destination, const s8 *source, u32 count)
{
    s8 *dst = destination;

    if (count != 0) {
        do {
            if ((*dst++ = *source++) == 0) {
                while (--count != 0)
                    *dst++ = 0;
                return destination;
            }
        } while (--count != 0);
    }
    return destination;
}

/** strcat: find the destination terminator, then copy the source onto it.
 * The return value is the untouched destination pointer, as in Standard C. */
s8 *func_0201524c(s8 *destination, const s8 *source)
{
    s8 *cursor = destination;

    while (*cursor++ != 0) {
        ;
    }
    cursor--;
    while ((*cursor++ = *source++) != 0) {
        ;
    }
    return destination;
}

/** strncat: append at most `count` bytes from `source` to the destination and
 * always NUL-terminate the result. Returns `destination`.
 * Evidence: after locating the destination terminator it copies while the
 * source is non-empty and count remains, then stores one NUL. */
s8 *func_0201527c(s8 *destination, const s8 *source, u32 count)
{
    s8 *s = destination;

    while (*s++ != 0) {
        ;
    }
    s--;
    if (count != 0) {
        do {
            if ((*s++ = *source++) == 0) {
                s--;
                break;
            }
        } while (--count != 0);
    }
    *s = 0;
    return destination;
}

/** strncmp: compare up to count bytes, stopping at a mismatch or both NULs.
 * Returns the signed difference of the first differing unsigned byte pair. */
s32 func_020153e0(const char *left, const char *right, u32 count)
{
    u8 a;
    u8 b;

    if (count != 0) {
        do {
            b = (u8)*right++;
            a = (u8)*left++;
            if (a != b) {
                return a - b;
            }
            if (a == 0) {
                break;
            }
        } while (--count != 0);
    }
    return 0;
}

/** strchr: find the first occurrence of `character` in `string`.
 * A zero character matches the terminator; otherwise a missing character
 * returns null. Evidence: the loop tests the loaded byte for zero before
 * comparing it, and the zero-character case returns the terminator pointer. */
s8 *func_02015414(const s8 *string, int character)
{
    s8 c;

    character = (s8)character;
    while ((c = *string++) != 0) {
        if (c == character)
            return (s8 *)string - 1;
    }
    if (character != 0)
        return 0;
    return (s8 *)string - 1;
}

/** strrchr: find the last occurrence of `character` in `string`.
 * A zero character matches the terminator; otherwise a missing character
 * returns null. Evidence: the pointer advances past each byte while a separate
 * result slot keeps the most recent match. */
s8 *func_02015450(const s8 *string, int character)
{
    s8 *found = 0;
    s8 c;
    s8 *p;

    character = (s8)character;
    p = (s8 *)string + 1;
    c = string[0];
    while (c != 0) {
        if (c == character)
            found = p - 1;
        c = *p++;
    }
    if (found != 0)
        return found;
    if (character != 0)
        return 0;
    return p - 1;
}

/** strstr: find the first occurrence of `substring` in `string`.
 * An empty substring matches at the start, a missing substring returns null,
 * and comparison stops as soon as the candidate cannot contain the substring.
 * Evidence: the inner loop walks both strings in lockstep and only reports a
 * match when the substring cursor lands on its terminator. */
u8 *func_02015498(const u8 *string, const u8 *substring)
{
    const u8 *p = string;
    const u8 *next;
    u8 first;
    u8 c;

    if (substring == 0 || *substring == 0)
        return (u8 *)p;
    first = *substring;
    next = p + 1;
    c = *p;
    while (c != 0) {
        if (c == first) {
            const u8 *a = next;
            const u8 *b = substring + 1;
            u8 ca, cb;

            do {
                cb = *b++;
                ca = *a++;
            } while (ca == cb && ca != 0);
            if (cb == 0)
                return (u8 *)(next - 1);
        }
        c = *next++;
    }
    return 0;
}

/** One character of the MSL scanned-input state. Operation 0 reads a byte and
 * returns -1 at the terminator (recording that fact), operation 1 pushes a
 * byte back (or clears the end flag), and operation 2 reports the end flag.
 * Evidence: both the scanf engine and the integer converters call this with
 * those three operations and read the return value as a character. */
s32 func_02015018(void *context, s32 character, s32 operation)
{
    MslInBuffer *state = context;
    s8 c;

    switch (operation) {
    case 0:
        c = *state->input;
        if (c == 0) {
            state->atEnd = 1;
            return -1;
        }
        state->input++;
        return (u8)c;
    case 1:
        if (state->atEnd == 0)
            state->input--;
        else
            state->atEnd = 0;
        return character;
    case 2:
        return state->atEnd;
    default:
        return 0;
    }
}

/** Decimal rounding state used by the %e/%f/%g formatter: a sign byte, a
 * 16-bit decimal exponent, a digit count and the digit bytes themselves.
 * The layout is fixed by func_02012bc8, which passes a pointer here. */
typedef struct MslDecimal {
    s8 negative;
    s8 pad;
    s16 exponent;
    u8 length;
    s8 digits[1];
} MslDecimal;

/** Round the decimal digit string to `index` digits, half to even. Trailing
 * zeros created by a carry are removed and a carry out of the leading digit
 * bumps the exponent and leaves a single "1". A negative index resets the
 * value to "0" with exponent 0. Evidence: func_02012bc8 calls this only from
 * its %e/%f/%g paths with a digit position, before emitting the exponent. */
void func_02012aa4(MslDecimal *decimal, s32 index)
{
    s8 *digits;
    s8 *p;
    s8 *end;
    s8 digit;
    s32 carry;

    if (index >= 0)
        goto normal;

zero:
    decimal->exponent = 0;
    decimal->length = 1;
    decimal->digits[0] = '0';
    return;

normal:
    if (index >= decimal->length)
        return;

    digits = decimal->digits;
    p = digits + index + 1;
    digit = *--p - '0';
    if (digit == 5) {
        end = digits + decimal->length;
        do {
            end--;
            if (end <= p)
                break;
        } while (*end == '0');
        if (end == p)
            carry = p[-1] & 1;
        else
            carry = 1;
    } else {
        carry = digit > 5;
    }

    if (index == 0)
        goto finish;
    do {
        digit = *--p - '0' + carry;
        carry = digit > 9;
        if (carry != 0 || digit == 0) {
            index--;
        } else {
            *p = digit + '0';
            goto finish;
        }
    } while (index != 0);

finish:
    if (carry != 0) {
        decimal->exponent++;
        decimal->length = 1;
        decimal->digits[0] = '1';
        return;
    }
    if (index == 0)
        goto zero;
    decimal->length = index;
}

/** Formats a double for %e/%f/%g conversions. */
enum justification_options { left_justification, right_justification, zero_fill };
enum sign_options { only_minus, sign_always, space_holder };
enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    wchar_argument,
    intmax_argument,
    size_argument,
    ptrdiff_argument,
    long_double_argument
};
typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

typedef struct MslFloatDecimal {
    s8 negative;
    s8 pad;
    s16 exponent;
    u8 length;
    u8 digits[32];
} MslFloatDecimal;

typedef struct MslDecForm {
    char style;
    char pad;
    short digits;
} MslDecForm;


extern void func_0201c7c8(const MslDecForm *format, double number, MslFloatDecimal *value);
extern s8 *func_02012080(s32 num, char *buff, print_format format);

s8 *func_02012bc8(double num, char *buff, print_format format)
{
    MslFloatDecimal dec;
    MslDecForm form;
    s8 *p;
    s8 *q;
    int n, digits, sign;
    int int_digits, frac_digits;
    int radix_marker;
    int c;

    radix_marker = '.';

    if (format.precision > 509) {
        return 0;
    }

    form.style = 0;
    form.digits = 0x20;
    func_0201c7c8(&form, num, &dec);
    p = (s8 *)dec.digits + dec.length;

    while (dec.length > 1 && *--p == '0') {
        --dec.length;
        ++dec.exponent;
    }

    switch (*dec.digits) {
    case '0':
        dec.exponent = 0;
        break;
    case 'I':
        if (num < 0) {
            p = (s8 *)buff - 5;
            c = format.conversion_char;
            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 512)) {
                __memcpy(p, data_0213d1c4, 5);
            } else {
                __memcpy(p, data_0213d1cc, 5);
            }
        } else {
            p = (s8 *)buff - 4;
            c = format.conversion_char;
            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 512)) {
                __memcpy(p, data_0213d1d4, 4);
            } else {
                __memcpy(p, data_0213d1d8, 4);
            }
        }
        return p;
    case 'N':
        if (dec.negative) {
            p = (s8 *)buff - 5;
            c = format.conversion_char;
            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 512)) {
                __memcpy(p, data_0213d1dc, 5);
            } else {
                __memcpy(p, data_0213d1e4, 5);
            }
        } else {
            p = (s8 *)buff - 4;
            c = format.conversion_char;
            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 512)) {
                __memcpy(p, data_0213d1ec, 4);
            } else {
                __memcpy(p, data_0213d1f0, 4);
            }
        }
        return p;
    }

    dec.exponent += dec.length - 1;
    p = (s8 *)buff;
    *--p = 0;

    switch (format.conversion_char) {
    case 'g':
    case 'G':
        if (dec.length > format.precision) {
            func_02012aa4((MslDecimal *)&dec, format.precision);
        }
        if (dec.exponent < -4 || dec.exponent >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.length - 1;
            }
            if (format.conversion_char == 'g') {
                format.conversion_char = 'e';
            } else {
                format.conversion_char = 'E';
            }
            goto e_format;
        }
        if (format.alternate_form) {
            format.precision -= dec.exponent + 1;
        } else {
            if ((format.precision = dec.length - (dec.exponent + 1)) < 0) {
                format.precision = 0;
            }
        }
        goto f_format;
    case 'e':
    case 'E':
    e_format:
        if (dec.length > format.precision + 1) {
            func_02012aa4((MslDecimal *)&dec, format.precision + 1);
        }
        n = dec.exponent;
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }
        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        *--p = sign;
        *--p = format.conversion_char;
        if ((s8 *)buff - p + format.precision > 509) {
            return 0;
        }
        if (dec.length < format.precision + 1) {
            for (n = format.precision + 1 - dec.length + 1; --n;) {
                *--p = '0';
            }
        }
        for (n = dec.length, q = (s8 *)dec.digits + dec.length; --n;) {
            *--p = *--q;
        }
        if (format.precision || format.alternate_form) {
            *--p = radix_marker;
        }
        *--p = *dec.digits;
        if (dec.negative)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';
        break;
    case 'f':
    case 'F':
    f_format:
        if ((frac_digits = -dec.exponent + dec.length - 1) < 0) {
            frac_digits = 0;
        }
        if (frac_digits > format.precision) {
            func_02012aa4((MslDecimal *)&dec, dec.length - (frac_digits - format.precision));
            if ((frac_digits = -dec.exponent + dec.length - 1) < 0) {
                frac_digits = 0;
            }
        }
        if ((int_digits = dec.exponent + 1) < 0) {
            int_digits = 0;
        }
        if (int_digits + frac_digits > 509) {
            return 0;
        }
        q = (s8 *)dec.digits + dec.length;
        for (digits = 0; digits < (format.precision - frac_digits); ++digits) {
            *--p = '0';
        }
        for (digits = 0; digits < frac_digits && digits < dec.length; ++digits) {
            *--p = *--q;
        }
        for (; digits < frac_digits; ++digits) {
            *--p = '0';
        }
        if (format.precision || format.alternate_form) {
            *--p = radix_marker;
        }
        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.length; ++digits) {
                *--p = '0';
            }
            for (; digits < int_digits; ++digits) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.negative) {
            *--p = '-';
        } else if (format.sign_options == sign_always) {
            *--p = '+';
        } else if (format.sign_options == space_holder) {
            *--p = ' ';
        }
        break;
    }

    return p;
}

/** strcmp: compare two NUL-terminated strings and return the signed
 * difference of the first differing unsigned byte pair, or zero when equal.
 * The word-at-a-time path is used only when the strings share alignment, so
 * the byte tails preserve the exact ANSI result. The loop test is the cheaper
 * conservative form; a false positive falls into the byte comparison. */
s32 func_020152cc(const s8 *left, const s8 *right)
{
    u32 a;
    u32 b;
    u32 diff;
    u32 align;
    u32 count;

    a = (u8)*left;
    b = (u8)*right;
    diff = a - b;
    if (diff != 0)
        return diff;
    if (((u32)right & 3) != ((u32)left & 3))
        goto bytes;
    align = (u32)left & 3;
    if (align != 0) {
        if (a == 0)
            return 0;
        count = 3 - align;
        if (count != 0) {
            do {
                a = (u8)*++left;
                b = (u8)*++right;
                diff = a - b;
                if (diff != 0)
                    return diff;
                if (a == 0)
                    return 0;
            } while (--count != 0);
        }
        left++;
        right++;
    }

    a = *(const u32 *)left;
    b = *(const u32 *)right;
    if (((a + 0xfefefeffu) & ~a & 0x80808080u) != 0)
        goto compare_byte;
    while (a == b) {
        a = *(const u32 *)(left += 4);
        b = *(const u32 *)(right += 4);
        if ((a + 0xfefefeffu) & 0x80808080u)
            goto compare_byte;
    }
    left--;
    right--;
    goto bytes;

compare_byte:
    a = (u8)*left;
    b = (u8)*right;
    diff = a - b;
    if (diff != 0)
        return diff;

bytes:
    if (a == 0)
        return 0;
    do {
        a = (u8)*++left;
        b = (u8)*++right;
        diff = a - b;
        if (diff != 0)
            return diff;
    } while (a != 0);
    return 0;
}

/** Copy a terminated string, using aligned words when possible.
 * Evidence: MSL string.c in zeldaret/tp uses the same alignment prefix,
 * zero-byte test and byte tail; destination must hold the complete string. */
char* func_02015134(char* dst, const char* src) {
    register unsigned char *destb, *fromb;
    register u32 w, t, align;

    fromb = (unsigned char*)src;
    destb = (unsigned char*)dst;

    if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
        goto bytecopy;
    }

    if (align) {
        if ((*destb = *fromb) == 0) {
            return dst;
        }

        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) {
                return dst;
            }
        }
        ++destb;
        ++fromb;
    }

    w = *((int*)(fromb));

    t = w + 0xfefefeffu;
    t &= ~w;
    t &= 0x80808080u;
    if (t) {
        goto bytecopy;
    }
    destb -= 4;

    do {
        destb += 4;
        *(u32 *)destb = w;
        fromb += 4;
        w = *(u32 *)fromb;

        t = w + 0xfefefeffu;
            t &= ~w;
            t &= 0x80808080u;
        if (t) {
            goto adjust;
        }
    } while (1);

adjust:
    destb += 4;

bytecopy:
    if ((*destb = *fromb) == 0) {
        return dst;
    }

    do {
        if ((*(++destb) = *(++fromb)) == 0) {
            return dst;
        }
    } while (1);

    return dst;
}

/** Parse an unsigned integer with the scanner's base and overflow rules.
 * Evidence: MSL strtoul.c in zeldaret/tp calls its reader with this layout;
 * scanned, negative and overflow are caller-owned output words. */
extern u32 func_02016750(s32 base, s32 limit, MslReadFn read, void *context,
                         s32 *scanned, s32 *negative, s32 *overflow);
/** MSL errno storage; overflow writes ERANGE (34), as in public strtoul.c. */
extern s32 data_02155d30;

/** Borrowed MSL character classification and uppercase tables.
 * See DEC-541: a human must configure these symbols before linking this TU. */
extern const u16 data_0212b01c[];
extern const u8 data_0212af9c[];

/** MSL scanner states are bit flags so terminal and successful states can
 * be tested without changing the public source state machine. */
enum scan_states {
    start = 0x01,
    check_for_zero = 0x02,
    leading_zero = 0x04,
    need_digit = 0x08,
    digit_loop = 0x10,
    finished = 0x20,
    failure = 0x40
};

/** Parse a 32-bit unsigned magnitude through a borrowed character callback.
 * Evidence: zeldaret/tp MSL strtoul.c supplies this state machine. Output
 * words receive consumed count, sign and overflow; no context is retained. */
u32 func_02016750(int base, int max_width, int (*ReadProc)(void*, int, int),
                        void* ReadProcArg, int* chars_scanned, int* negative, int* overflow) {
    int scan_state = start;
    int count = 0;
    int spaces = 0;
    u32 value = 0;
    u32 value_max = 0;
    int c;

    *negative = *overflow = 0;

    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = failure;
    } else {
        c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
    }

    if (base != 0) {
        value_max = 0xffffffffu / base;
    }

    while (count <= max_width && c != -1 && !(scan_state & (finished | failure))) {
        switch (scan_state) {
        case start:
            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 256)) {
                c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                count--;
                spaces++;
                break;
            }

            if (c == '+') {
                c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
            } else if (c == '-') {
                c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                *negative = 1;
            }

            scan_state = check_for_zero;
            break;

        case check_for_zero:
            if (base == 0 || base == 16) {
                if (c == '0') {
                    scan_state = leading_zero;
                    c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                    break;
                }
            }

            scan_state = need_digit;
            break;

        case leading_zero:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = need_digit;
                c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                break;
            }

            if (base == 0) {
                base = 8;
            }

            scan_state = digit_loop;
            break;

        case need_digit:
        case digit_loop:
            if (base == 0) {
                base = 10;
            }

            if (!value_max) {
                value_max = 0xffffffffu / base;
            }

            if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 8)) {
                if ((c -= '0') >= base) {
                    if (scan_state == digit_loop) {
                        scan_state = finished;
                    } else {
                        scan_state = failure;
                    }

                    c += '0';
                    break;
                }
            } else if (!(c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 1) || ((c < 0 || c >= 128 ? c : data_0212af9c[c]) - 'A' + 10) >= base) {
                if (scan_state == digit_loop) {
                    scan_state = finished;
                } else {
                    scan_state = failure;
                }

                break;
            } else {
                c = (c < 0 || c >= 128 ? c : data_0212af9c[c]) - 'A' + 10;
            }

            if (value > value_max) {
                *overflow = 1;
            }

            value *= base;

            if (c > (0xffffffffu - value)) {
                *overflow = 1;
            }

            value += c;
            scan_state = digit_loop;
            c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
            break;
        }
    }

    if (!(scan_state & (leading_zero | digit_loop | finished))) {
        count = 0;
        value = 0;
        *chars_scanned = 0;
    } else {
        count--;
        *chars_scanned = count + spaces;
    }

    (*ReadProc)(ReadProcArg, c, 1);
    return value;
}

/** Parse a 64-bit unsigned magnitude with the 32-bit scanner callback contract.
 * Evidence: zeldaret/tp MSL strtoul.c supplies the same states and overflow
 * checks, extended to an unsigned long long accumulator and limit. */
u64 func_02016b38(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg,
                              int* chars_scanned, int* negative, int* overflow) {
    int scan_state = start;
    int count = 0;
    int spaces = 0;
    u64 value = 0;
    u64 value_max = 0;
    u64 ullmax = 0xffffffffffffffffULL;
    int c;

    *negative = *overflow = 0;

    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = failure;
    } else {
        c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
    }

    if (base != 0) {
        value_max = ullmax / base;
    }

    while (count <= max_width && c != -1 && !(scan_state & (finished | failure))) {
        switch (scan_state) {
            case start:
                if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 256)) {
                    c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                    count--;
                    spaces++;
                    break;
                }

                if (c == '+') {
                    c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                } else if (c == '-') {
                    c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                    *negative = 1;
                }

                scan_state = check_for_zero;
                break;

            case check_for_zero:
                if (base == 0 || base == 16) {
                    if (c == '0') {
                        scan_state = leading_zero;
                        c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                        break;
                    }
                }

                scan_state = need_digit;
                break;

            case leading_zero:
                if (c == 'X' || c == 'x') {
                    base = 16;
                    scan_state = need_digit;
                    c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                    break;
                }

                if (base == 0) {
                    base = 8;
                }

                scan_state = digit_loop;
                break;

            case need_digit:
            case digit_loop:
                if (base == 0) {
                    base = 10;
                }

                if (!value_max) {
                    value_max = ullmax / base;
                }

                if ((c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 8)) {
                    if ((c -= '0') >= base) {
                        if (scan_state == digit_loop) {
                            scan_state = finished;
                        } else {
                            scan_state = failure;
                        }

                        c += '0';
                        break;
                    }
                } else if (!(c < 0 || c >= 128 ? 0 : data_0212b01c[c] & 1) || ((c < 0 || c >= 128 ? c : data_0212af9c[c]) - 'A' + 10) >= base) {
                    if (scan_state == digit_loop) {
                        scan_state = finished;
                    } else {
                        scan_state = failure;
                    }

                    break;
                } else {
                    c = (c < 0 || c >= 128 ? c : data_0212af9c[c]) - 'A' + 10;
                }

                if (value > value_max) {
                    *overflow = 1;
                }

                value *= base;

                if (c > (ullmax - value)) {
                    *overflow = 1;
                }

                value += c;
                scan_state = digit_loop;
                c = (count++, (*ReadProc)(ReadProcArg, 0, 0));
                break;
        }
    }

    if (!(scan_state & (leading_zero | digit_loop | finished))) {
        count = 0;
        value = 0;
        *chars_scanned = 0;
    } else {
        count--;
        *chars_scanned = count + spaces;
    }

    (*ReadProc)(ReadProcArg, c, 1);
    return value;
}


/** Convert a string to an unsigned long, optionally returning the end cursor.
 * Evidence: the public MSL strtoul wrapper has the same reader, INT_MAX scan
 * limit, unsigned negation and ERANGE store as the delinked instructions. */
u32 func_02016fa4(const char *string, char **end, s32 base)
{
    u32 value;
    s32 count, negative, overflow;
    MslInBuffer state;

    state.input = (const s8 *)string;
    state.atEnd = 0;
    value = func_02016750(base, 0x7fffffff, func_02015018, &state,
                         &count, &negative, &overflow);
    if (end)
        *end = (char *)string + count;
    if (overflow) {
        value = 0xffffffffu;
        data_02155d30 = 34;
    } else if (negative) {
        value = -value;
    }
    return value;
}

