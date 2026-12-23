/* cf-test
purpose = "Check non-deduced dependent arguments after deduction of a later parameter."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.deduct", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct Id {
  using type = T;
};
template <class A, class B> struct Box {};
template <class T> struct Valid {
  static constexpr bool enabled = sizeof(T) > 0;
};
template <class T>
  requires Valid<T>::enabled
int choose(Box<typename Id<T>::type, T>) {
  return 40;
}
int choose(...) { return 2; }
int main() { return choose(Box<char, int>{}) + choose(Box<int, int>{}); }
