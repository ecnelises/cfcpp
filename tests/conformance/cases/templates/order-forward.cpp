/* cf-test
purpose = "Prefer a pointer pattern over a forwarding reference for a pointer lvalue"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> int pick(T *) { return 42; }
template <class T> int pick(T &&) { return 0; }
int main() {
  int a;
  int *p = &a;
  return pick(p);
}
