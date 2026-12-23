/* cf-test
purpose = "Preserve equal type requirements across two occurrences of a parameter"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T, class U> int pick(T, U) { return 0; }
template <class T> int pick(T, T) { return 42; }
int main() {
  int i = 42;
  return pick(i, i);
}
