/* cf-test
purpose = "Check both a pointer to a member and a pointer to a member function."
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
int main() { return pick<int S::*, int (S::*)()>(); }
