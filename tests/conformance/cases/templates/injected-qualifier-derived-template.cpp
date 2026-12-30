/* cf-test
purpose = "Resolve an injected base specialization after a repeated derived name."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
using A = Box<int>;
struct D : Box<int> {};
using E = D;
int main() { return D::D::Box::k; }
