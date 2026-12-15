#ifndef QUOTE_H
#define QUOTE_H

#ifdef __cplusplus
extern "C" {
#endif


#define QUOTE_COUNT 100

// Address: 0x001A471C
extern char *rgstrQuoteTexts1A471C[QUOTE_COUNT + 1];

// Address: 0x001AF228
extern int dwQuoteSeed1AF228;

// Address: 0x0006007D
char *GetRandomQuote(void);

#ifdef __cplusplus
}
#endif

#endif
