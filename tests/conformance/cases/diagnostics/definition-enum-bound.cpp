/* cf-test
purpose = "An array bound requires the definition that supplies its fixed value."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  int a[X<int>::q]; // cf-fail
};
} // namespace N
int main() { return 42; }
