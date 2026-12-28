/* cf-test
purpose = "Reject a call with more member elements than class elements."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(Pair<U, V>... p) { return (sizeof(p) + ... + 30); }
};
int main() {
  return Left<int, short>{}.f(Pair<int, short>{}, Pair<short, int>{}, // cf-fail
                              Pair<int, int>{});
}
