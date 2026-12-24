/* cf-test
purpose = "Retain lvalue binding to a named rvalue reference in C++20."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "run"
result = 42
years = [20]
*/
int &f(int &&a) { return a; }
int main() { return f(42); }
