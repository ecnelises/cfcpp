/* cf-test
purpose = "Fold arithmetic on an enclosing pack size during partial ordering."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.variadic"]
mode = "run"
result = 42
*/
template <unsigned I> struct Tag {};
template <class... Args> struct S {
  template <class T, unsigned I> int pick(T *, Tag<I>) const { return 1; }
  template <class T> int pick(T *, Tag<sizeof...(Args) + 0>) const {
    return 42;
  }
  int call() const {
    short n = 0;
    return pick<short>(&n, Tag<2>{});
  }
};
int main() { return S<int, int>{}.call(); }
