/* cf-test
purpose = "A hidden friend can check a member declared later in its class."
clauses = ["dcl.contract.func", "class.friend", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  friend int f(X x) pre(x.n > 0) { return x.n; }
  int n;
};
int main() { return f(X{42}); }
