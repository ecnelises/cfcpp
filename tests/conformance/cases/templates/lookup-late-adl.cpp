/* cf-test
purpose = "A later template in the associated namespace participates at instantiation"
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {};
}
int pick(...) { return 0; }
template <class T> int f(T x) { return pick(x); }
namespace N {
template <class U> int pick(U) { return 42; }
}
int main() { return f(N::X{}); }
