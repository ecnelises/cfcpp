/* cf-test
purpose = "Deduce a parameter type following a leading attribute."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int f([[indeterminate]] T n) { return n; }
int main() { return f(42); }
