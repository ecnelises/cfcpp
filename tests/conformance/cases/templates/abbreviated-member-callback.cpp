/* cf-test
purpose = "Deduce the return type of a pointer to a const member function."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct Value { int answer() const { return 42; } };
int call(auto (Value::*member)() const) { return (Value{}.*member)(); }
int main() { return call(&Value::answer); }
