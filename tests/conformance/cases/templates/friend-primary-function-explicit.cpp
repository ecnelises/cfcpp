/* cf-test
purpose = "Name the merged specialization with a qualified template-id."
clauses = ["temp.friend"]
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
template<class... U> int f(E e, U &&...hs) { return 42; }
int test() { return L::f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
