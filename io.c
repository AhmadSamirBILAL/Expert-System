#include "io.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

static void trim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r' || isspace((unsigned char)s[n-1]))) {
        s[n-1] = '\0';
        n--;
    }
    size_t i = 0;
    while (s[i] && isspace((unsigned char)s[i])) i++;
    if (i > 0) memmove(s, s + i, strlen(s + i) + 1);
}

bool lire_ligne(const char *prompt, char *buf, size_t cap) {
    if (prompt) printf("%s", prompt);
    if (!fgets(buf, (int)cap, stdin)) return false;
    trim(buf);
    return true;
}

bool lire_entier(const char *prompt, int *out) {
    char buf[64];
    if (!lire_ligne(prompt, buf, sizeof(buf))) return false;
    if (buf[0] == '\0') return false;
    char *end = NULL;
    long v = strtol(buf, &end, 10);
    if (end == buf || *end != '\0') return false;
    *out = (int)v;
    return true;
}

void pause_console(void) {
    char buf[8];
    printf("\n(Press Enter to continue)");
    fflush(stdout);
    fgets(buf, (int)sizeof(buf), stdin);
}