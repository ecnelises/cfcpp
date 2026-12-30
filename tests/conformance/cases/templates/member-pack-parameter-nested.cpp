/* cf-test
purpose = "Dependent nested type lookup uses both the supplied member type and enclosing types."
clauses = ["temp.variadic", "temp.param"]
mode = "run"
result = 42
*/
template<class... T> struct A {
  using type = int;
};
template<class... R> struct X {
  template<class U, typename A<U, R...>::type N = 42> int f() { return N; }
};
int main() { return X<char, int>{}.f<long>(); }
