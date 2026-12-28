/* cf-test
purpose = "Preserve the fixed class position when matching an alias template."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class T, class U> using Alias = Pair<T, U>;
template<class... U> struct Left {
  template<class... V> int f(Alias<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
int main() {
  return Left<int, short>{}.f(Pair<int, short>{}, Pair<short, int>{});
}
