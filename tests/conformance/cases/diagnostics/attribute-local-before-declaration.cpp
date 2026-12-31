/* cf-test
purpose = "A later variable is outside its scope at the earlier initializer."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = x; // cf-fail
  T x = arg;
  return n;
}
int main() { return f(42); }
