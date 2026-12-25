/* cf-test
purpose = "A call with a concrete parameter inside a function template cannot acquire a later associated overload"
clauses = ["temp.res", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N { struct Arg {}; }
int pick(...) { return 42; }
template<class T> int f(T, N::Arg a) { return pick(a); }
namespace N { int pick(Arg) { return 0; } }
int main() { return f(0, N::Arg{}); }
