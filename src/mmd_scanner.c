#include <stdlib.h>

#include "mmd_scanner.h"


/// Build a scanner for a given text
Scanner mmd_scanner(const char * text, size_t len) {
	Scanner s;

	s.text = text;
	s.stop = s.text + len;
	s.start = text;
	s.cur = s.start;
	s.depth = 0;

	s.allow_meta = 1;

	return s;
}
