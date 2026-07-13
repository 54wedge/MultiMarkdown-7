#ifndef IL8N_LIBMULTIMARKDOWN7_H
#define IL8N_LIBMULTIMARKDOWN7_H


#define kNumberOfLanguages 7
#define kNumberOfStrings


static const char * il8n[kNumberOfStrings][kNumberOfLanguages] = {
	{
		"return to body",				// English
		"Regresar al texto",			// Español
		"Zum Haupttext",				// Deutsch
		"Retour au texte principal",	// Français
		"Ga terug naar tekstlichaam",	// Nederlands
		"Återgå till textkroppen",		// Svenska
		"חזור/י לגוף הטקסט",			// Hebrew - עברית
	},
	{
		"see footnote",					// English
		"Ver nota a pie de página",		// Español
		"Siehe Fußnote",				// Deutsch
		"Voir note de bas de page",		// Français
		"Zie vootnot",					// Nederlands
		"Se fotnot",					// Svenska
		"ראה/י הערה",					// Hebrew - עברית
	},
	{
		"see citation",					// English
		"Ver referencia",				// Español
		"Siehe Zitat",					// Deutsch
		"Voir citation",				// Français
		"Zie citaat",					// Nederlands
		"Se citat",						// Svenska
		"ראה/י ציטוט",					// Hebrew - עברית
	},
	{
		"see glossary",					// English
		"Ver glosario",					// Español
		"Siehe Glossar",				// Deutsch
		"Voir glossaire",				// Français
		"Zie woordenlijst",				// Nederlands
		"Se ordlista",					// Svenska
		"ראה/י מילון מונחים",			// Hebrew - עברית
	}
};


#endif
