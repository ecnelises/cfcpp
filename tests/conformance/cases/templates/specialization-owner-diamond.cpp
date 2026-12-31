/* cf-test
purpose = "Merge multiple using paths that reach a single primary."
clauses = ["temp.spec", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct P {};
} // namespace N
namespace A {
using N::P;
}
namespace B {
using N::P;
}
using namespace A;
using namespace B;
template<class U> struct P<U *> {
  static constexpr int n = 42;
};
int main() { return N::P<char *>::n; }
