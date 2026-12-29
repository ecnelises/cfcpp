/* cf-test
purpose = "Find the friend through a derived argument."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E e, T &&...t);
};
struct Other {
  template<class... T> friend int f(E e, T &&...t);
};
template<class... T> int f(E e, T &&...hs) { return 42; }
struct D : E {};
int test() { return f(D{}, 42); }
} // namespace L
int main() { return L::test(); }
