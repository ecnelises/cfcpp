/* cf-test
purpose = "Retain the declaring class through nested template arguments"
clauses = ["temp.static", "temp.inst"]
mode = "run"
result = 42
*/
template <class U> struct X {};
namespace N {
struct T {};
template <class V> struct A {
  template <class U> static constexpr int size = sizeof(U);
};
} // namespace N
static_assert(N::A<int>::size<X<N::T>> == 1);
int main() { return 42; }
