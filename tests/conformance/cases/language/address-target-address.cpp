/* cf-test
purpose = "Apply an explicit address operator to a function template operand."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> T f(T n) { return n + 2; }
struct A {
  int operator>>(int (*op)(int)) const { return op(40); }
};
int main() { return A{} >> &f; }
