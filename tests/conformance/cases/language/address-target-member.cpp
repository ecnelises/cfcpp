/* cf-test
purpose = "A member operator chooses the matching ordinary function from an overload set."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
int f(int n) { return n + 2; }
long f(long) { return 0; }
struct A {
  int operator+(int (*op)(int)) const { return op(40); }
};
int main() { return A{} + f; }
