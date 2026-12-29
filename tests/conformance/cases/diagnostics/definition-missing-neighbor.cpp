/* cf-test
purpose = "Another class template in the same namespace also needs arguments."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.argument"
*/
namespace N {
template<class> struct Other {
  using P = int;
};
} // namespace N
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  using A = typename N::Other::P; // cf-fail
};
} // namespace N
int main() { return 42; }
