/* cf-test
purpose = "The result of an implicit conversion function can promote to a wider target in list-initialization."
clauses = ["over.match.conv", "dcl.init.list", "conv.prom"]
mode = "run"
result = 42
*/
struct Value {
  operator short() const { return 21; }
};
int main() {
  int a{Value{}};
  int b = {Value{}};
  return a + b;
}
