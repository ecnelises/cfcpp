/* cf-test
purpose = "An abbreviated definition can redeclare a function template with an explicit head."
clauses = ["dcl.fct", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int value(T);
int value(auto n) { return n; }
int main() { return value(42); }
