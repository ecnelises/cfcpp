/* cf-test
purpose = "Writing a static datum through a temporary evaluates its producer exactly once"
clauses = ["class.static.data","expr.ref"]
mode = "run"
result = 42
*/
int count;
struct A {
  static int data;
};
int A::data = 40;
A make() {
  ++count;
  return {};
}
int main() {
  ++make().data;
  return A::data + count;
}
