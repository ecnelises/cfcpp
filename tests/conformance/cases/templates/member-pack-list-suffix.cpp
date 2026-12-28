/* cf-test
purpose = "Match an explicit expansion followed by a fixed argument inside the list."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct Left {
  template<class... V> int f(List<Pair<U, V>..., int>) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f<short, int>(
      List<Pair<int, short>, Pair<short, int>, int>{});
}
