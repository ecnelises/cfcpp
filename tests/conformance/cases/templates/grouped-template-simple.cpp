/* cf-test
purpose = "Parentheses around the name leave deduction from the parameter unchanged."
clauses = ["dcl.meaning", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int(f)(T a) { return a; }
int main() { return f(42); }
