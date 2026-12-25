/* cf-test
purpose = "Deduction through an array of const pointers allows a qualification conversion after substitution."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T const * const data[]) { return *data[0]; }
int main() { int n = 42; int *p = &n; return read(&p); }
