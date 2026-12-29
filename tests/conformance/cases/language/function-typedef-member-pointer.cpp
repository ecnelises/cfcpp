/* cf-test
purpose = "Invoke a const member through a pointer formed from a typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
struct S {
  int n;
  int add(int i) const { return n + i; }
};
typedef int Op(int) const;
int main() {
  Op S::*p = &S::add;
  S s{40};
  return (s.*p)(2);
}
