/* cf-test
purpose = "Discard a reversed hidden friend with a fixed incompatible first operand before instantiating its dependent result"
clauses = ["temp.deduct", "over.match.oper", "temp.friend"]
mode = "run"
result = 42
*/
template<class U> struct Match {
  static_assert(sizeof(U) == sizeof(int));
  using type = bool;
};
struct X {
  char bytes[17];
  template<class T>
  friend auto operator==(X &&, T v) -> typename Match<T>::type { return v == 42; }
};
int main() { return X{} == 42 ? 42 : 0; }
