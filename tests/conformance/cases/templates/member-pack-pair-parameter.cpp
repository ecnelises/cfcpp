/* cf-test
purpose = "Deduce the member pack against each fixed class element in a parameter pack."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(Pair<U, V>... p) { return (sizeof(p) + ... + 30); }
};
int main() {
  return Left<int, short>{}.f(Pair<int, short>{}, Pair<short, int>{});
}
