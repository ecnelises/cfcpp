/* cf-test
purpose = "Account for value category in fixed reference conversions before return substitution"
clauses = ["temp.deduct", "dcl.init.ref"]
mode = "run"
result = 42
*/
template<class T> struct Error {
  static_assert(sizeof(T) == 0);
  using type = int;
};
template<class T> auto pick(int &&, T) -> typename Error<T>::type;
int pick(...) { return 42; }
int main() { int n = 0; return pick(n, 1); }
