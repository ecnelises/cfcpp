/* cf-test
purpose = "Two extern declarations suffice to compute the type in sizeof."
clauses = ["temp.decls", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> extern int v;
template<class T> extern int v;
int main() { return sizeof(v<double>) * 10 + 2; }
