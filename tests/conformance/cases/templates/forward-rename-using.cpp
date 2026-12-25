/* cf-test
purpose = "A class named through a using-declaration retains identity across a definition with renamed parameters"
clauses = ["temp.param", "temp.inst", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace A {
template<class T, class U, int N> struct Box;
}
using A::Box;
using Saved = Box<int, long, 2>;
namespace A {
template<class U, class T, int Value> struct Box {
  U i;
  T j;
  static constexpr int n = Value;
};
}
int main() {
  Saved b{10, 30};
  A::Box<int, long, 2>* p = &b;
  return p->i + p->j + Saved::n;
}
