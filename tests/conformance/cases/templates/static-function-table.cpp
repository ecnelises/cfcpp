/* cf-test
purpose = "Taking a member address in an inline static initializer retains its definition after completion"
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct Tables {
  static int next(int n) { return n + 1; }
  using Fn = int (*)(int);
  static inline constexpr Fn calls[] = {&next};
  static void never() { static_assert(sizeof(T) == 0); }
};
int main() { return Tables<int>::calls[0](41); }
