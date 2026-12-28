/* cf-test
purpose = "Form the exception specification after both packs have been bound."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V>
  int eval(V... v) noexcept((((sizeof(U) + sizeof(V)) == 6) && ...)) {
    int a[] = {sum<(sizeof(U) + sizeof(V))...>()};
    return a[0];
  }
};
int main() {
  static_assert(noexcept(A<int, short>{}.eval(short(), 2)));
  return A<int, short>{}.eval(short(), 2);
}
