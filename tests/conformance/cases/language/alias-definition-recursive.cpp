/* cf-test
purpose = "Refer to the injected name within the record definition."
clauses = ["dcl.typedef", "class.pre"]
mode = "run"
result = 42
*/
using A = struct B {
  B *next;
  int x;
};
int main() {
  B a{nullptr, 42};
  A b{&a, 1};
  return b.next->x;
}
