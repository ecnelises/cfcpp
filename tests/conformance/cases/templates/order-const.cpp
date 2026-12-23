/* cf-test
purpose = "Ignore outer const on a reference before ordering pointer and unconstrained patterns"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> int pick(T *) { return 42; }
template <class T> int pick(const T &) { return 0; }
int main() {
  int a;
  int *const p = &a;
  return pick(p);
}
