/* cf-test
purpose = "A friend in a nested class keeps the original namespace contract scope."
clauses = ["dcl.contract.func", "class.friend", "basic.scope.contract"]
mode = "run"
result = 42
years = [26]
*/
int f(int n) pre(n > 0);
struct A {
  struct B {
    friend int f(int);
  };
};
int f(int x) { return x; }
int main() { return f(42); }
