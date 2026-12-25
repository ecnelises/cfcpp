/* cf-test
purpose = "Fail deduction for a non-convertible non-dependent argument before substituting a dependent return type"
clauses = ["temp.deduct", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Err {
  static_assert(sizeof(T) == 0);
  using type = int;
};
struct X {};
template<class T> typename Err<T>::type pick(X, T);
int pick(...) { return 42; }
int main() { return pick(1, 2); }
