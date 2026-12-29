/* cf-test
purpose = "Keep the same storage after substituting the destination reference."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
template<class T, class S> T &cast(S &src) { return (T &)src; }
int main() {
  unsigned n = 41;
  cast<int>(n) = 42;
  return n;
}
