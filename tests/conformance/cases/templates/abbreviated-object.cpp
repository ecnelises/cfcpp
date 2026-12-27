/* cf-test
purpose = "An explicit object parameter participates in an abbreviated member redeclaration."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
years = [23, 26]
*/
struct Counter {
  int base;
  int add(this auto const &self, auto x);
};
int Counter::add(this auto const &obj, auto y) { return obj.base + y; }
int main() { return Counter{40}.add(2); }
