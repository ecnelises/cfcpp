/* cf-test
purpose = "Preserve qualifications nested within a pointer when comparing patterns"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T> int pick(T *) { return 0; }
template <class T> int pick(const T *) { return 42; }
int main() {
  const int n = 0;
  return pick(&n);
}
