/* cf-test
purpose = "Resolve a nested alias template in a function template with an independent qualifier."
clauses = ["temp.names", "temp.res"]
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
template<class> int g() {
  S::template A<int> v;
  return v.x;
}
int main() { return g<int>(); }
