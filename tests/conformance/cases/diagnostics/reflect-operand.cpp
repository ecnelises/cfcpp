/* cf-test
purpose = "A splice requires a reflection operand"
clauses = ["basic.splice"]
mode = "diagnose"
code = "E.splice.operand"
years = [26]
*/
int main() {
  return [:42:]; // cf-fail
}
