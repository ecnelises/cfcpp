/* cf-test
purpose = "An ordinary non-member wins over a member template at equal rank."
clauses = ["over.match.oper","over.match.best"]
mode = "run"
result = 42
*/
struct X {
  template <class T> int operator+(T) const { return 1; }
};
int operator+(const X &, int) { return 42; }
int main() {
  X x;
  return x + 1;
}
