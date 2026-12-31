/* cf-test
purpose = "Recognize placeholder deduction for a const reference."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int run(T t, int n) {
  const auto &v = 42;
  return missing(v); // cf-fail
  return 0;
}
int main() { return 42; }
