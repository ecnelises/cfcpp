/* cf-test
purpose = "Keep a single candidate when the pack is empty."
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
template<class... T> int f(E e, T &&...xs) { return 42; }
int test() { return f(E{}); }
} // namespace L
int main() { return L::test(); }
