/* cf-test
purpose = "Allow a namespace prefix before the class template."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct B {
  T n;
  void operator()(T x) { n = x; }
};
} // namespace N
struct D : N::B<int> {
  void f() { N::B<int>::operator()(42); }
};
int main() {
  D d{};
  d.f();
  return d.n;
}
