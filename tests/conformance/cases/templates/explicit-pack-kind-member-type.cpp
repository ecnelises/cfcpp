/* cf-test
purpose = "Select a member template accepting a type pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
struct S {
  template<class... T> int pick() { return 40 + sizeof...(T); }
  template<int... N> int pick() { return (N + ... + 0); }
};
int main() { return S{}.pick<int, double>(); }
