/* cf-test
purpose = "Select the fixed pack-size overload at the end of a member template recursion."
clauses = ["temp.deduct.partial", "temp.func.order", "temp.variadic"]
mode = "run"
result = 42
*/
template <unsigned I> struct Tag {};
template <class... Args> struct S {
  template <class T, unsigned I> int pick(T *p, Tag<I>) const {
    return pick<T>(p, Tag<I + 1>{});
  }
  template <class T> int pick(T *, Tag<sizeof...(Args)>) const { return 42; }
  int call() const {
    short n = 0;
    return pick<short>(&n, Tag<0>{});
  }
};
int main() { return S<int, int>{}.call(); }
