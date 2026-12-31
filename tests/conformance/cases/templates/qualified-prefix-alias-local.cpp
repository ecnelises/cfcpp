/* cf-test
purpose = "A type alias for the qualifier preserves lookup of a nested alias template."
clauses = ["temp.names", "basic.lookup.qual"]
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
  S::template A<int> v;
  return v.x;
}
