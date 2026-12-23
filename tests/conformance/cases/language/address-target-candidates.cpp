/* cf-test
purpose = "Eliminate an operator candidate whose target type cannot select a function."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
int f(int n) { return n + 2; }
int f(int n, int m) { return n + m; }
struct A {
  int operator<<(int (*op)(int)) { return op(40); }
  int operator<<(void (*op)(double)) { return 1; }
};
int main() { return A{} << f; }
