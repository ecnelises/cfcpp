/* cf-test
purpose = "An array type in a size query needs a complete element type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using R = int[sizeof(X<int>[2])]; // cf-fail
};
} // namespace N
int main() { return 42; }
