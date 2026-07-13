#include <stdio.h>
#include <stdlib.h>

#define F(i,n) for(int i= 0;i<n;i++)

char * s[] = {
	"****",
	"____"
};



int main(int argc, char * const argv[]) {
	fprintf(stdout, "title:  Emphasis Test\nlatexconfig:    article\n\n");

	// Basic
	int c = 1;

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "%.*sfoo%.*s\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "%.*sfoo bar%.*s\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "%.*sfoo%.*s bar\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "foo %.*sbar%.*s\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "%.*sfoo %.*sbar%.*s foo%.*s\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i], 1 + j % 3, s[i], 1 + j / 3, s[i]);
		}
	}


	// Intraword
	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "%.*sfoo%.*sbar\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}

	fprintf(stdout, "# %d #\n\n", c++);

	F(i, 2) {
		F(j, 9) {
			fprintf(stdout, "foo%.*sbar%.*s\n\n", 1 + j / 3, s[i], 1 + j % 3, s[i]);
		}
	}
}
