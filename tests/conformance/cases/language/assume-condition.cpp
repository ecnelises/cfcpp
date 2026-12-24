/* cf-test
purpose = "Allow contextual conversion and conditional operands without running side effects"
clauses = ["dcl.attr.assume"]
mode = "run"
result = 42
years = [23, 26]
*/
struct Flag {
  int *p;
  explicit operator bool() const { return ++*p == 43; }
};
int main() {
  int n = 42;
  [[assume(Flag{&n})]];
  [[assume(n ? ++n == 43 : false)]];
  [[assume((n = 10))]];
  return n;
}
