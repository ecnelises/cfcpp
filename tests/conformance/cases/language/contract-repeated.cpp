/* cf-test
purpose = "Allow corresponding result and parameter names to change, preserving the first sequence."
clauses = ["dcl.contract.func", "dcl.contract.res"]
mode = "run"
result = 42
years = [26]
*/
int i;
bool mark(int x) {
  i = i * 10 + x;
  return true;
}
constexpr int add(const int n) post(r : r > 0) post(z : z == n + 1) {
  return n + 1;
}
int f(const int x) pre(mark(1)) post(r : r == x && mark(3));
int f(const int y) pre(mark(1)) post(t : t == y && mark(3)) {
  mark(2);
  return y;
}
int main() { return f(add(41)) == 42 && i == 123 ? 42 : 0; }
