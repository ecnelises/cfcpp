/* cf-test
purpose = "Keep the instantiation failure in a function body needed for return type deduction."
clauses = ["temp.deduct", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> auto probe(T x) {
  return missing(x); // cf-fail
}
template <class T> auto read(T x) -> decltype(probe(x)) { return 0; }
int read(...) { return 42; }
int main() { return read(0); }
