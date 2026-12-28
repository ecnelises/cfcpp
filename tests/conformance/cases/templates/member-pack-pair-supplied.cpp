/* cf-test
purpose = "Match explicit member arguments after a fixed class prefix."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(U... u, Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f<short, int>(1, short(), Pair<int, short>{},
                                          Pair<short, int>{});
}
