/* cf-test
purpose = "Reject too many elements inside the nested template-id."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct Left {
  template<class... V> int f(List<Pair<U, V>...>) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f( // cf-fail
      List<Pair<int, short>, Pair<short, int>, Pair<int, char>>{});
}
