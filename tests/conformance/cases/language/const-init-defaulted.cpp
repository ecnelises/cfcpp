/* cf-test
purpose = "Inherited and nested default member initializers make an array const-default-constructible"
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct B {
  int x = 14;
};
struct X : B {
  int y = 7;
};
int main() {
  const X a[2];
  return a[0].x + a[0].y + a[1].x + a[1].y;
}
