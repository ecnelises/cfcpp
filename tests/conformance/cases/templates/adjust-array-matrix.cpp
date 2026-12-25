/* cf-test
purpose = "An adjusted array of rows retains the inner bound for indexing."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T data[][2]) { return data[0][1]; }
int main() { int a[1][2]{{0, 42}}; return read(a); }
