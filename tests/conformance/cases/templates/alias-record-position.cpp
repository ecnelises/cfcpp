/* cf-test
purpose = "A second reversal restores both positional arguments in a class alias."
clauses = ["temp.alias", "temp.arg.type"]
mode = "run"
result = 42
*/
template<class X, class Y> struct Pair { X first; Y second; };
template<class T, class U> using Swapped = Pair<U, T>;
template<class A, class B> using Restored = Swapped<B, A>;
template<class X, class Y> using Restored = Pair<X, Y>;
int main() {
  Restored<int, long> pair{20, 22};
  return pair.first + int(pair.second);
}
