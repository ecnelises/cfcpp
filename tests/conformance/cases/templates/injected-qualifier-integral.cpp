/* cf-test
purpose = "Use a static data member as an integral template argument."
clauses = ["temp.arg.nontype"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
template<int V> struct T {
  static constexpr int v = V;
};
int main() { return T<B::B::val>::v; }
