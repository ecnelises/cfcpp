/* cf-test
purpose = "Substitute enclosing and member type packs in an alias template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> struct C {
  static constexpr int value = (Ns + ... + 30);
};
template<class... U> struct A {
  template<class... V> using total = C<(sizeof(U) + sizeof(V))...>;
};
int main() { return A<int, short>::total<short, int>::value; }
