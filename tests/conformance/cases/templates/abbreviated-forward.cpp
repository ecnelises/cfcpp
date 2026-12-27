/* cf-test
purpose = "A definition and a declaration with different parameter names denote one abbreviated function template."
clauses = ["dcl.fct", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
*/
int value(auto a);
int value(auto b) { return b; }
int main() { return value(42); }
