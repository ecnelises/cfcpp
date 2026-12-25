/* cf-test
purpose = "A parameter adjusted from array to pointer is more specialized than an unconstrained value."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T[]) { return 42; }
template<class T> int read(T) { return 1; }
int main() { int n = 42; return read(&n); }
