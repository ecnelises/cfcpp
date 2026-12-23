/* cf-test
purpose = "An inherited postfix increment receives the dummy int argument."
clauses = ["over.match.oper","over.unary"]
mode = "run"
result = 42
*/
struct B {
  int v;
  int operator++(int) { return v++; }
};
struct D : B {};
int main() {
  D d{{41}};
  int n = d++;
  return n == 41 ? d.v : 1;
}
