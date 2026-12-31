/* cf-test
purpose = "Use an alias template in a conditional initializer."
clauses = ["temp.names", "stmt.ambig"]
mode = "run"
result = 42
*/
struct B {
  template<class> struct H {
    int x = 42;
  };
  template<class X> using A = H<X>;
};
using S = B;
int main() {
  if (S::template A<int> v{}; true)
    return v.x;
  return 0;
}
