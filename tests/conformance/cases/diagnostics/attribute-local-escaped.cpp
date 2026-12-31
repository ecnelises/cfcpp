/* cf-test
purpose = "A local binding ends with the compound statement."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  {
    [[maybe_unused]] T n = arg;
  }
  return n; // cf-fail
}
int main() { return f(42); }
