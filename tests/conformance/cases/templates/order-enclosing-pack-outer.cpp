/* cf-test
purpose = "Treat the size of an instantiated outer pack as a fixed template argument."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.variadic"]
mode = "run"
result = 42
*/
template <unsigned I> struct Tag {};
template <class... Args> struct S {
  template <class T, unsigned I> int pick(T *, Tag<I>) const { return 1; }
  template <class T> int pick(T *, Tag<sizeof...(Args)>) const { return 42; }
  int call() const {
    short n = 0;
    return pick<short>(&n, Tag<2>{});
  }
};
int main() { return S<int, int>{}.call(); }
