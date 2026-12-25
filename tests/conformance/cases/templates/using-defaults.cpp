/* cf-test
purpose = "Using-declarations keep observing defaults supplied on a later class template definition"
clauses = ["temp.param", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace A {
template <class> struct Box;
template <int> struct N;
template <template<class> class> struct Wrap;
}
namespace B {
using A::Box;
using A::N;
using A::Wrap;
}
namespace A {
template <class T = int> struct Box { T n; };
template <int I = 40> struct N { static constexpr int n = I; };
template <template<class> class F = Box> struct Wrap { F<int> b; };
}
int main() {
  B::Wrap<> wrap{{1}};
  return B::N<>::n + wrap.b.n + B::Box<>{1}.n;
}
