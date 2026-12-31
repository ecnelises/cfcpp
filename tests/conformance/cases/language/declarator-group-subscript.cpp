/* cf-test
purpose = "Use a subscript and arithmetic to disambiguate a call."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
int n;
struct A {
  int value;
};
int assign(int x) { return n = x + 1; }
int main() {
  int array[] = {40};
  void(assign(array[0] + 1));
  return n == 42 ? 42 : 1;
}
