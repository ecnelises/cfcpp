/* cf-test
purpose = "An unnamed array parameter can match a pointer."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T[]) { return 42; }
int main() { int n = 42; return read(&n); }
