/* cf-test
purpose = "Match supplied member elements in a nested parameter template-id."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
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
  return Left<int, short>{}.f<short, int>(
      List<Pair<int, short>, Pair<short, int>>{});
}
