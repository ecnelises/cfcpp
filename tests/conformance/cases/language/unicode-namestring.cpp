/* cf-test
purpose = "Encode named characters into UTF-8 including a zero code unit."
clauses = ["lex.charset","lex.string"]
mode = "diagnose"
[cxx20]
mode = "diagnose"
code = "E.lex.unicode.version"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
int main(){const char8_t *s=u8"\N{GREEK SMALL LETTER LAMDA}\N{NULL}*";return s[0]==206&&s[1]==187&&s[2]==0?s[3]:0;} // cf-fail
