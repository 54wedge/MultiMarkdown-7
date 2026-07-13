#include <stdlib.h>
#include <stdio.h>

#include "char.h"

// Shortcuts to assign values to characters in lookup table
#define punctuation(x)	table[x] |= CHAR_PUNCTUATION
#define whitespace(x)	table[x] |= CHAR_WHITESPACE
#define alpha(x)		table[x] |= CHAR_ALPHA
#define digit(x)		table[x] |= CHAR_DIGIT
#define line_ending(x)	table[x] |= CHAR_LINE_ENDING
#define intraword(x)	table[x] |= CHAR_INTRAWORD
#define upper(x)		table[x] |= CHAR_UPPER
#define lower(x)		table[x] |= CHAR_LOWER

#define USE_EXTENDED_ASCII_disabled 1

int main( int argc, char ** argv ) {
	unsigned char table[256] = {0};

	// Define punctuation
	punctuation('.');
	punctuation('!');
	punctuation('?');

	punctuation(',');
	punctuation(';');
	punctuation(':');

	punctuation('"');
	punctuation('\'');
	punctuation('`');
	punctuation('~');

	punctuation('(');
	punctuation(')');
	punctuation('{');
	punctuation('}');
	punctuation('[');
	punctuation(']');

	punctuation('#');
	punctuation('$');
	punctuation('%');
	punctuation('+');
	punctuation('-');
	punctuation('=');
	punctuation('<');
	punctuation('>');

	punctuation('&');
	punctuation('@');
	punctuation('\\');
	punctuation('/');
	punctuation('^');

	punctuation('*');
	punctuation('_');

	punctuation('|');


	// Define intra-word punctuation
	intraword('\'');
	intraword('-');

	// Define whitespace
	whitespace(' ');
	whitespace('\t');


	// Define line endings
	line_ending('\n');
	line_ending('\r');
	line_ending('\0');		// Count EOF as line ending


	// Define digits
	for (char i = '0'; i <= '9'; ++i) {
		digit(i);
	}

	// Define alpha
	for (char i = 'a'; i <= 'z'; ++i) {
		alpha(i);
		lower(i);
	}

	for (char i = 'A'; i <= 'Z'; ++i) {
		alpha(i);
		upper(i);
	}


	// Extended ASCII
#ifdef USE_EXTENDED_ASCII

	// Punctuation ranges
	for (int i = 132; i < 138; ++i) {
		punctuation(i);
	}

	for (int i = 145; i < 156; ++i) {
		punctuation(i);
	}

	for (int i = 161; i < 192; ++i) {
		punctuation(i);
	}


	// Alphanumeric ranges
	for (int i = 192; i < 215; ++i) {
		alpha(i);
	}

	for (int i = 216; i < 247; ++i) {
		alpha(i);
	}

	for (int i = 248; i < 256; ++i) {
		alpha(i);
	}

	// Isolated extended ASCII characters
	for (int i = 128; i < 256; ++i) {
		switch (i) {
			case 128:
			case 130:
			case 139:
			case 215:
			case 247:
				punctuation(i);
				break;

			case 160:
				whitespace(i);
				break;

			case 131:
			case 138:
			case 140:
			case 142:
			case 156:
			case 158:
			case 159:
				alpha(i);
				break;

			default:
				break;
		}
	}

#endif


	// Print output as 16 x 16 table
	for (int i = 0; i < 16; ++i) {
		for (int j = 0; j < 16; ++j) {
			fprintf(stdout, "%3d,", table[i * 16 + j]);
		}

		fprintf(stdout, "\n");
	}
}
