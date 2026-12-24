/* cf-test
purpose = "A declaration with a spliced type needs typename"
clauses = ["basic.splice"]
mode = "diagnose"
code = "E.splice.expression"
years = [26]
*/
int main() {
  [:^^int:] x = 42; // cf-fail
  return x;
}
