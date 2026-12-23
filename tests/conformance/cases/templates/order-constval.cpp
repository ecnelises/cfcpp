/* cf-test
purpose = "Treat a value and a const reference as equally specialized after removing top level cv"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T> int pick(T) { return 0; }
template <class T> int pick(const T &) { return 42; }
int main() {
  int i = 0;
  return pick(i); // cf-fail
}
