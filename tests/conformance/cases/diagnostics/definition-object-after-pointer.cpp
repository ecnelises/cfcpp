/* cf-test
purpose = "The later object in a declarator list is not a pointer."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  X<int> *ptr, obj; // cf-fail
};
} // namespace N
int main() { return 42; }
