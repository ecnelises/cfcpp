/* cf-test
purpose = "Check conversions to unnamed parameters supplied by the class pack."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(U..., Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f(nullptr, short(), Pair<int, short>{}, // cf-fail
                              Pair<short, int>{});
}
