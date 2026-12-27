/* cf-test
purpose = "A pointer to a data member can use a placeholder for the member type."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct Value { int n; };
int read(auto Value::*member) { return Value{42}.*member; }
int main() { return read(&Value::n); }
