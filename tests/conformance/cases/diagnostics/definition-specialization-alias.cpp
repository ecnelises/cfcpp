/* cf-test
purpose = "A member qualifier can name a fixed specialization through an alias."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = X<int>;
  using F = typename A::P; // cf-fail
};
} // namespace N
int main() { return 42; }
