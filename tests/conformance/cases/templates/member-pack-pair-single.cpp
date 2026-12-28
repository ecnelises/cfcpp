/* cf-test
purpose = "Expand one fixed argument before the corresponding pair."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(U... u, Pair<U, V>... p) {
    return (sizeof(p) + ... + 36);
  }
};
int main() { return Left<int>{}.f(1, Pair<int, short>{}); }
