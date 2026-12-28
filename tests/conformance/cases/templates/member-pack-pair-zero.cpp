/* cf-test
purpose = "Remove the empty prefix and deduce an empty trailing pack."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(U... u, Pair<U, V>... p) {
    return (sizeof(p) + ... + 42);
  }
};
int main() { return Left<>{}.f(); }
