/* cf-test
purpose = "Use deduction before comparing constraints on different patterns"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T>
  requires true
int pick(T) {
  return 0;
}
template <class T> int pick(T *) { return 42; }
int main() {
  int i;
  return pick(&i);
}
