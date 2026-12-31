/* cf-test
purpose = "A leading attribute cannot declare an unrelated name."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = arg;
  return absent; // cf-fail
}
int main() { return f(42); }
