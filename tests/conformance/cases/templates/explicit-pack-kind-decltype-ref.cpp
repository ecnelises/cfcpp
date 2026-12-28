/* cf-test
purpose = "Bind the reference type of a parenthesized global variable."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
struct S {
  using type = int;
  static constexpr int a = 13, b = 29;
};
S s;
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<decltype((s)), int>(); }
