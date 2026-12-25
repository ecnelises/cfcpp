/* cf-test
purpose = "An array parameter of pointers keeps both levels of indirection."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T *data[]) { return **data; }
int main() { int n = 42; int *p = &n; return read(&p); }
