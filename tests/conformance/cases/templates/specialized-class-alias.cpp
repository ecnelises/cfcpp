/* cf-test
purpose = "A specialization written with an alias applies to another spelling of the same type."
clauses = ["temp.expl.spec", "temp.alias"]
mode = "run"
result = 42
*/
using Result = const int;
template<class T> struct Value { static int f() { return 0; } };
template<> struct Value<Result> { static int f(); };
int Value<const int>::f() { return 42; }
int main() { return Value<int const>::f() + Value<int>::f(); }
