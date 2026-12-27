/* cf-test
purpose = "A hidden friend with an abbreviated parameter is found by argument-dependent lookup."
clauses = ["dcl.fct", "temp.friend", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct Counter {
  int base;
  friend int add(Counter c, auto y) { return c.base + y; }
};
int main() { return add(Counter{40}, 2); }
