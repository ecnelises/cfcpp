/* cf-test
purpose = "A data member can still carry no_unique_address."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
struct X {};
struct Y {
  [[no_unique_address]] X x;
  int n = 42;
};
int main() {
  Y y;
  return y.n;
}
