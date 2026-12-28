/* cf-test
purpose = "Start the pair expansion after an ordinary leading parameter."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(int, Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f(1, Pair<int, short>{}, Pair<short, int>{});
}
