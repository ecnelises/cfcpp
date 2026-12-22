/* cf-test
purpose = "A built-in three-way comparison needs a visible declaration of its comparison category."
clauses = ["expr.spaceship"]
mode = "diagnose"
code = "E.compare.header"
*/
int f() {
  auto v = 1 <=> 2; // cf-fail
  return v<0;
}
