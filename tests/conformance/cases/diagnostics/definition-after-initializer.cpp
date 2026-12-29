/* cf-test
purpose = "A default member initializer does not cover a later declarator."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  int i = X<int>::q, a[X<int>::q]; // cf-fail
};
} // namespace N
int main() { return 42; }
