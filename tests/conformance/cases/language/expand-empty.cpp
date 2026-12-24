/* cf-test
purpose = "Evaluate the init-statement and empty object without instantiating a body"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
struct A {};
int n;
A f() {
  ++n;
  return {};
}
int main() {
  template for (n += 40; auto x : {}) { n += x; }
  template for (auto x : f()) { n += x; }
  template for (auto x : {1}) { n += x; }
  return n;
}
