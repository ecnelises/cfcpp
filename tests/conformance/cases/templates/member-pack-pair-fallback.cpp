/* cf-test
purpose = "Retain the non-template fallback if the class element is incompatible."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  int f(...) { return 42; }
  template<class... V> int f(Pair<U, V>... p) { return (sizeof(p) + ... + 15); }
};
int main() {
  return Left<int, short>{}.f(Pair<char, short>{}, Pair<short, int>{});
}
