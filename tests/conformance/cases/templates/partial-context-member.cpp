/* cf-test
purpose = "A dependent member type serves as a non-deduced operand on either side of a call."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct X {
  using type = X;
};
template <class T> int score(const T &, const T &) { return 42; }
template <class T> int score(const typename T::type &, const T &) { return 1; }
template <class T> int score(const T &, const typename T::type &) { return 2; }
int main() {
  X x;
  return score(x, x);
}
