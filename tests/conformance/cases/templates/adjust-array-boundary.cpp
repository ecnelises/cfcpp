/* cf-test
purpose = "An outer bound does not restrict a pointer supplied to an array parameter."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T data[7]) { return *data; }
int main() { int n = 42; return read(&n); }
