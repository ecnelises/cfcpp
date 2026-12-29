/* cf-test
purpose = "An alias cannot turn an incomplete object type into a valid field type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = X<int>;
  A obj; // cf-fail
};
} // namespace N
int main() { return 42; }
