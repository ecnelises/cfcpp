/* cf-test
purpose = "A copy retains the field values when the original is changed."
clauses = ["class.bit","class.copy.ctor"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 5;
  unsigned y : 6;
};
int main() {
  S a{2, 40};
  S b = a;
  a.x = 1;
  return b.x + b.y;
}
