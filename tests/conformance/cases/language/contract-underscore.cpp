/* cf-test
purpose = "A result name and a parameter can both be name-independent."
clauses = ["dcl.contract.res", "basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int f(int _) post(_ : true) { return 42; }
int main() { return f(1); }
