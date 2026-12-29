/* cf-test
purpose = "Use a prior function pointer parameter tag in another template and call through the alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct A {
  using Sig = void (*)(class IO &, T &);
};
template<class T> struct B {
  using Sig = void (*)(IO &, T &);
};
struct IO {
  int n;
};
} // namespace N
void f(N::IO &i, int &v) { v = i.n; }
int main() {
  N::B<int>::Sig g = f;
  N::IO i{42};
  int n = 0;
  g(i, n);
  return n;
}
