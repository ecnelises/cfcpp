/* cf-test
purpose = "A non-const intermediate pointer prevents a deep qualification conversion after deduction."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T const *data[]) { return 1; }
int read(...) { return 42; }
int main() { int n = 42; int *p = &n; return read(&p); }
