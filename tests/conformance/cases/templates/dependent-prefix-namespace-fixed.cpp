/* cf-test
purpose = "A fixed specialization is independent of the enclosing function template."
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
  N::H<int>::Val a;
  return a.x;
}
int main() { return foo<int>(); }
