/* cf-test
purpose = "Inherit predicates across a renamed function template definition."
clauses = ["dcl.contract.func", "temp.over.link", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
int step;
bool mark(int n) {
  step = step * 10 + n;
  return true;
}
template <class T> int f(const T x) pre(x > 0) post(i : i == x && mark(2));
template <class U> int f(const U a) {
  mark(1);
  return a;
}
int main() { return f(42) == 42 && step == 12 ? 42 : 0; }
