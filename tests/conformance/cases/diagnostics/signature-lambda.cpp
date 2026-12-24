/* cf-test
purpose = "Preserve the primary error inside a lambda in the substituted return type."
clauses = ["temp.deduct", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T>
auto read(T) -> decltype([]() {
  return T::missing(); // cf-fail
}()) {
  return 0;
}
int read(...) { return 42; }
int main() { return read(0); }
