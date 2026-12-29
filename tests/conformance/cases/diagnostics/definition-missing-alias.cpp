/* cf-test
purpose = "Namespace aliases preserve the identity of a class template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {}
namespace Alias = N;
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = typename Alias::X::P; // cf-fail
};
} // namespace N
int main() { return 42; }
