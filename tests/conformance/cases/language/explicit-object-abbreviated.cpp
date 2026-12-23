/* cf-test
purpose = "Preserve constness in an abbreviated function template"
clauses = ["dcl.fct","dcl.spec.auto","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this auto &&self) { return self.x; }
};
int main() {
  const S s{42};
  return s.get();
}
