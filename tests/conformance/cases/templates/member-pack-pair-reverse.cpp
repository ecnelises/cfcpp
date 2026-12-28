/* cf-test
purpose = "Check a fixed class argument after deducing each member argument."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(Pair<V, U>... p) { return (sizeof(p) + ... + 30); }
};
int main() {
  return Left<short, int>{}.f(Pair<int, short>{}, Pair<short, int>{});
}
