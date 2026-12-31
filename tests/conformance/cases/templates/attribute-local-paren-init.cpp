/* cf-test
purpose = "A post-name attribute may precede a parenthesized initializer."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  T n [[maybe_unused]] (arg);
  return n;
}
int main() { return f(42); }
