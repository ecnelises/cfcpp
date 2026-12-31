/* cf-test
purpose = "Recognize a template parameter in a function pointer trailing return type."
clauses = ["temp.deduct.type", "dcl.fct"]
mode = "run"
result = 42
*/
template <class T> auto read() -> T { return 42; }
template <class T> int sum(auto (*f)()->T) { return f(); }
int main() { return sum(&read<int>); }
