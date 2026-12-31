/* cf-test
purpose = "Resolve the address of a specialization in a function pointer default argument."
clauses = ["temp.inst", "dcl.fct.default", "over.over"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Forward;
using Fn = int(*)();
int run(Fn f = &read<Forward>) { return f(); }
struct Forward { static constexpr int value = 42; };
int main() { return run(); }
