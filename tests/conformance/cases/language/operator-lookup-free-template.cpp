/* cf-test
purpose = "A template wins if it requires a better conversion than the member."
clauses = ["over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct X {
  int operator+(long) const { return 1; }
};
template <class T> int operator+(const X &, T) { return 42; }
int main() {
  X x;
  return x + 1;
}
