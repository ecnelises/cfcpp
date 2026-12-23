/* cf-test
purpose = "Deduce a forwarding reference from a non-const object"
clauses = ["dcl.fct","temp.deduct.call"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T> int get(this T &&self) { return self.x; }
};
int main() {
  S s{42};
  return s.get();
}
