/* cf-test
purpose = "Deduce the most derived type at the base member call"
clauses = ["dcl.fct","temp.deduct.call","class.derived"]
mode = "run"
result = 42
years = [23,26]
*/
struct Base {
  template <class D> int get(this const D &self) { return self.x; }
};
struct S : Base {
  int x;
};
int main() {
  S s{{}, 42};
  return s.get();
}
