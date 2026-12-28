/* cf-test
purpose = "Determine the kind of a qualified static member before choosing the overload."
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
int main() { return pick<S::a, S::b>(); }
