/* cf-test
purpose = "The assertion keyword cannot be a variable name in C++26."
clauses = ["lex.key"]
mode = "diagnose"
code = "E.parse"
years = [26]
*/
int contract_assert; // cf-fail
