/* cf-test
purpose = "An omitted array member invokes the element constructors before the body."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int n;
struct M {
  int x = ++n;
};
struct S {
  M arr[42];
  S() {}
};
int main() {
  S s;
  return s.arr[41].x;
}
