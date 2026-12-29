/* cf-test
purpose = "A const data member cannot have an incomplete type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  X<int> const obj; // cf-fail
};
} // namespace N
int main() { return 42; }
