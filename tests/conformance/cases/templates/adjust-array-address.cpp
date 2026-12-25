/* cf-test
purpose = "Use the adjusted pointer type when taking the address of a function template."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T data[]) { return *data; }
int main() { int (*p)(int *) = read; int n = 42; return p(&n); }
