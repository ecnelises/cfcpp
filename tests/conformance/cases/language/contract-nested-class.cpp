/* cf-test
purpose = "Resolve the contract in the complete nested and enclosing classes."
clauses = ["dcl.contract.func", "class.mem.general"]
mode = "run"
result = 42
years = [26]
*/
struct A {
  struct B {
    int f() pre(k == 42) post(r : r == k) { return k; }
  };
  static constexpr int k = 42;
};
int main() { return A::B{}.f(); }
