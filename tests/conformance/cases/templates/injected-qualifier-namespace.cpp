/* cf-test
purpose = "Resolve the injected name inside a namespace."
clauses = ["temp.arg.nontype"]
mode = "run"
result = 42
*/
namespace N {
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
} // namespace N
template<N::B::Choice V> constexpr int get() { return V == N::B::yes ? 42 : 0; }
int main() { return get<N::B::B::yes>(); }
