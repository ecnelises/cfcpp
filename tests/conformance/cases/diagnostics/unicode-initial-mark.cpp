/* cf-test
purpose = "A combining character cannot begin an identifier."
clauses = ["lex.name"]
mode = "diagnose"
code = "E.lex.identifier"
column = 16
*/
int main(){int ̀a=42;return ̀a;} // cf-fail
