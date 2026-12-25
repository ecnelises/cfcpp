/* cf-test
purpose = "A const specialization can be constexpr while a distinct non-const overload stays unchanged."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A { int f() const { return 12; } int f() { return 2; } };
template<> constexpr int A<int>::f() const { return 40; }
constexpr A<int> a;
static_assert(a.f() == 40);
int main() { return a.f() + A<int>{}.f(); }
