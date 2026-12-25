/* cf-test
purpose = "A reference to an array still supplies a deducible first bound."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T, int M> int read(T (&row)[M]) { return 40 + M; }
int main() { int a[2]{}; return read(a); }
