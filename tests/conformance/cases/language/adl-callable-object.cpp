/* cf-test
purpose = "A using-declaration for a function object suppresses ADL even with a templated call operator"
clauses = ["basic.lookup.argdep", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
struct Arg {};
int invoke(Arg) { return 0; }
}
namespace A {
struct Callable {
  template<class T> int operator()(T) const { return 42; }
};
Callable invoke;
}
using A::invoke;
int main() { return invoke(N::Arg{}); }
