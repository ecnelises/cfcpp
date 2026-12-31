/* cf-test
purpose = "Parse a function pointer returning a specialization of a nested alias template."
clauses = ["temp.names", "dcl.ambig.res"]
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
  S::template A<int> (*f)() = nullptr;
  S::template A<int> v;
  return v.x;
}
