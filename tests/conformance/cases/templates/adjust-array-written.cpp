/* cf-test
purpose = "Explicit type arguments and deduction use the same adjusted array parameter."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T data[]) { return *data; }
int main() { int n = 42; return read<int>(&n); }
