/* cf-test
purpose = "A call before an abbreviated definition retains its identity when the definition supplies the name."
clauses = ["dcl.fct", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
*/
int value(const auto &);
int main() { return value(42); }
int value(const auto &x) { return x; }
