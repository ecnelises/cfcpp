/* cf-test
purpose = "Reject competing deductions from the nested list and trailing arguments."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct Left {
  template<class... V> int f(List<Pair<U, V>...>, V... v) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f(List<Pair<int, short>, Pair<short, int>>{}, // cf-fail
                              short(), 'a');
}
