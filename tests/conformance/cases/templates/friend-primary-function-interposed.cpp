/* cf-test
purpose = "Retain the same primary across an intervening namespace declaration."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
struct E;
struct E {
  template<class... T> friend int f(E e, T &&...t);
};
template<class... T> int f(E, T &&...);
struct Other {
  template<class... T> friend int f(E e, T &&...t);
};
template<class... T> int f(E e, T &&...xs) { return 42; }
int test() { return f(E{}, 42); }
} // namespace L
int main() { return L::test(); }
