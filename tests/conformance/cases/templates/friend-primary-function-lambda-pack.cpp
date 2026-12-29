/* cf-test
purpose = "Invoke the deduced handler after forwarding the pack through a second template."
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
template<class... T> int f(E e, T &&...hs) { return (hs(1) + ...); }
template<class... U> int g(E e, U &&...args) {
  return f(static_cast<E &&>(e), static_cast<U &&>(args)...);
}
int test() {
  return g(E{}, [](int) { return 42; });
}
} // namespace L
int main() { return L::test(); }
