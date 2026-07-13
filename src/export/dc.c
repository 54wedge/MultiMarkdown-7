#include <stdio.h>
#include <stdlib.h>

#include "dc.h"


static char * dc_term[] = {
	[DC_CREATOR]		= "creator",
	[DC_IDENTIFIER]		= "identifier",
	[DC_LANGUAGE]		= "language",
	[DC_TITLE]			= "title",
	[DC_PUBLISHER]		= "publisher",
	[DC_DATE]			= "date",
};


void dc_write_term(text_buffer * out, enum dc_metadata term, const char * value, const char * id, const char * lead) {
	if (id) {
		if (lead) {
			text_buffer_append_printf(out, "<dc:%s id=\"%s\">%s%s</dc:%s>\n", dc_term[term], id, lead, value, dc_term[term]);
		} else {
			text_buffer_append_printf(out, "<dc:%s id=\"%s\">%s</dc:%s>\n", dc_term[term], id, value, dc_term[term]);
		}
	} else {
		if (lead) {
			text_buffer_append_printf(out, "<dc:%s>%s%s</dc:%s>\n", dc_term[term], lead, value, dc_term[term]);
		} else {
			text_buffer_append_printf(out, "<dc:%s>%s</dc:%s>\n", dc_term[term], value, dc_term[term]);
		}
	}
}


static char * language_code[] = {
	[LANGUAGE_EN] = "en",
	[LANGUAGE_ES] = "es",
	[LANGUAGE_DE] = "de",
	[LANGUAGE_FR] = "fr",
	[LANGUAGE_NL] = "nl",
	[LANGUAGE_SV] = "sv",
	[LANGUAGE_HE] = "he",
};

void dc_write_language(text_buffer * out, enum language lang) {
	dc_write_term(out, DC_LANGUAGE, language_code[lang], NULL, NULL);
}

