/* cf-test
purpose = "A qualified abbreviated definition matches the corresponding member template."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct Counter {
  int base;
  int add(auto n) const;
};
int Counter::add(auto x) const { return base + x; }
int main() { return Counter{40}.add(2); }
