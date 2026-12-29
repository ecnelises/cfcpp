/* cf-test
purpose = "A cv-qualifier preserves the requirement for a complete operand."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using R = int[sizeof(const X<int>)]; // cf-fail
};
} // namespace N
int main() { return 42; }
