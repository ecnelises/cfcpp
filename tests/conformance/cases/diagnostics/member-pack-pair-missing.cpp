/* cf-test
purpose = "Reject an empty function argument pack for a nonempty class pack."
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
  return Left<int, short>{}.f(); // cf-fail
}
