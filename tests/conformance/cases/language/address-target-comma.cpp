/* cf-test
purpose = "An overloaded comma supplies a function target for its right operand."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> T step(T x) { return x + 1; }
struct A {
  int operator,(int (*p)(int)) { return p(41); }
};
int main() { return (A{}, step); }
