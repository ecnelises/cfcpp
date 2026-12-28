/* cf-test
purpose = "Reject too few fixed arguments before a deduced pack."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(const U &...u, Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f(1, Pair<int, short>{}, // cf-fail
                              Pair<short, int>{});
}
