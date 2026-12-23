/* cf-test
purpose = "A selected function specialization's pointer type includes its evaluated nonthrowing specification."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int value(T n) noexcept(sizeof(T) == 1) { return n; }
int main() {
  int (*p)(char) noexcept = &value<char>;
  return p(42);
}
