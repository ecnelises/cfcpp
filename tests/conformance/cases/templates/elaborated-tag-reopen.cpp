/* cf-test
purpose = "Reopen the namespace to supply the definition."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct A {
  using Sig = void (*)(class IO &, T &);
};
} // namespace N
namespace N {
class IO {};
} // namespace N
int main() {
  N::A<int>::Sig f = nullptr;
  return f ? 1 : 42;
}
