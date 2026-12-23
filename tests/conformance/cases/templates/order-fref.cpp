/* cf-test
purpose = "Prefer an lvalue reference to a forwarding reference with the same transformed type"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> int pick(T &&) { return 0; }
template <class T> int pick(T &) { return 42; }
int main() {
  const int i = 0;
  return pick(i);
}
