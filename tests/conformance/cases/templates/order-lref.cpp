/* cf-test
purpose = "Keep a pointer and a const reference to a pointer indistinguishable"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T> int pick(T *) { return 0; }
template <class T> int pick(T *const &) { return 42; }
int main() {
  int i;
  int *p = &i;
  return pick(p); // cf-fail
}
