/* cf-test
purpose = "An immediate block can update a local reflection"
clauses = ["expr.reflect", "dcl.pre", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  consteval {
    auto t = ^^int;
    t = ^^bool;
    if (t != ^^bool)
      throw 0;
  }
  return 42;
}
