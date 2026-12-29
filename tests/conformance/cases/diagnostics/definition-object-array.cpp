/* cf-test
purpose = "An array member requires a complete element type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  X<int> values[2]; // cf-fail
};
} // namespace N
int main() { return 42; }
