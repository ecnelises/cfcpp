/* cf-test
purpose = "Update an object pointer by reference and return the very same pointer lvalue."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct P {
  int *p;
  operator int *&() { return p; }
};
int main() {
  int a[] = {0, 42, 2};
  P p{a};
  p += 2;
  int *&cur = (p -= 1);
  return *cur;
}
