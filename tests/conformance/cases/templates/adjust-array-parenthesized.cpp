/* cf-test
purpose = "An explicit pointer to an array matches the adjusted row type."
clauses = ["dcl.fct", "temp.deduct.type", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T, int M> int read(T (*row)[M]) { return 40 + M; }
int main() { int a[1][2]{}; return read(a); }
