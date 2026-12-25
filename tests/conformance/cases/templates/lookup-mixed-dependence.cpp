/* cf-test
purpose = "Substituted and non-dependent parameters of identical type retain different ADL lookup points"
clauses = ["temp.res", "temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N { struct X {}; }
int select(...) { return 20; }
template<class T> int sum(T t, N::X x) { return select(t) + select(x); }
namespace N { int select(X) { return 22; } }
int main() { return sum(N::X{}, N::X{}); }
