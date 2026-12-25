/* cf-test
purpose = "An assignment defaulted out of class copies the fields and returns the destination."
clauses = ["dcl.fct.def.default", "class.copy.assign"]
mode = "run"
result = 42
*/
struct Value { int n; Value &operator=(const Value &); };
Value &Value::operator=(const Value &) = default;
int main() { Value a{42}; Value b{0}; auto &r = (b = a); return &r == &b ? b.n : 1; }
