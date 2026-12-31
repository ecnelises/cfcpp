/* cf-test
purpose = "Explicit disambiguators work through a qualified specialization."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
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
  typename N::H<T>::template F<double> a;
  return a.x;
}
int main() { return foo<int>(); }
