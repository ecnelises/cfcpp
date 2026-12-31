/* cf-test
purpose = "A fixed class type with a leading attribute declares a local."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
struct H {
  int n;
};
template<class T> int f(T arg) {
  [[maybe_unused]] H a{arg};
  return a.n;
}
int main() { return f(42); }
