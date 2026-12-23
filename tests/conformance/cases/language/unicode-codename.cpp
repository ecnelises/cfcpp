/* cf-test
purpose = "Accept an Extension I ideograph introduced by Unicode 15.1."
clauses = ["lex.charset","lex.name"]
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
int main(){int \N{CJK UNIFIED IDEOGRAPH-2EBF0}=42;return \U0002ebf0;} // cf-fail
