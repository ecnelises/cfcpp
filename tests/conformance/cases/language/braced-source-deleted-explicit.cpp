/* cf-test
purpose = "Prefer the direct row parameter when an explicit deleted overload would be needed to create the copy source."
clauses = ["over.match.list", "over.match.ctor"]
mode = "run"
result = 42
*/
struct Row {
  int n;
  Row(int a, int b) : n(a * b) {}
};
struct Data {
  int n;
  Data(Row r) : n(r.n) {}
  explicit Data(int, int) = delete;
};
int main() {
  Data d({6, 7});
  return d.n;
}
