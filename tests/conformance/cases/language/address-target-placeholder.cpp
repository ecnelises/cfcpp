/* cf-test
purpose = "Instantiate a placeholder result after parameter deduction succeeds."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> auto twice(T n) { return 2 * n; }
int main() {
  int (*p)(int) = twice;
  return p(21);
}
