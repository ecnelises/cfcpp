/* cf-test
purpose = "The first bound alone cannot supply a non-type template argument."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T, int M> int read(T row[M]) { return 1; }
int read(...) { return 42; }
int main() { int a[2]{}; return read(a); }
