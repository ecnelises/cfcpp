/* cf-test
purpose = "Array arguments decay to pointers before matching an array parameter."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T data[]) { return data[0]; }
int main() { int a[]{42}; return read(a); }
