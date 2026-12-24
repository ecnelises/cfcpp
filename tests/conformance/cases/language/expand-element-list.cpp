/* cf-test
purpose = "List-initialize each record from an inner brace group"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int a;
};
int main() {
  int n = 0;
  template for (S a : {{1}, {41}}) { n += a.a; }
  return n;
}
