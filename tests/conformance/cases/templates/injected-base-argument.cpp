/* cf-test
purpose = "Use an injected template name as the argument of a template template parameter."
clauses = ["temp.local", "class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct Base {
  T n;
};
template <template <class> class A> struct X {
  A<int> a;
};
struct Both : Base<int>, Base<short> {
  X<Base> first;
};
int main() {
  Both b{};
  b.first.a.n = 42;
  return b.first.a.n;
}
