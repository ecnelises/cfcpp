/* cf-test
purpose = "Declare a member using a function alias and define it out of line."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using Op = int(int);
struct X {
  Op plus;
};
int X::plus(int i) { return i + 2; }
int main() {
  X x;
  return x.plus(40);
}
