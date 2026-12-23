/* cf-test
purpose = "Require one deduction direction to succeed for every argument"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T, class U> int pick(T **, U) { return 0; }
template <class T, class U> int pick(T, U *) { return 42; }
int main() {
  int a, *p = &a;
  return pick(&p, p); // cf-fail
}
