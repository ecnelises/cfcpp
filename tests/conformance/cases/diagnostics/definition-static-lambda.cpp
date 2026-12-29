/* cf-test
purpose = "A lambda in a static initializer cannot make the primary complete."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  static constexpr int n = []() {
    return X<int>::q; // cf-fail
  }();
};
} // namespace N
int main() { return 42; }
