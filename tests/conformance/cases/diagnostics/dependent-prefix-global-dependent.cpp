/* cf-test
purpose = "A global namespace qualifier preserves template argument dependence."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct M {
  struct Val {
    int x = 42;
  };
  template<class> struct F {
    using Val = M::Val;
    int x = 42;
  };
};
namespace N {
template<class> struct H : M {};
} // namespace N
template<class T> int foo() {
  ::N::H<T>::Val a; // cf-fail
  return a.x;
}
int main() { return foo<int>(); }
