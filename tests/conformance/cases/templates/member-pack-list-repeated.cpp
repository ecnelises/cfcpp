/* cf-test
purpose = "Check consistency of a deduced zipped list with later member arguments."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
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
  return Left<int, short>{}.f(List<Pair<int, short>, Pair<short, int>>{},
                              short(), 2);
}
