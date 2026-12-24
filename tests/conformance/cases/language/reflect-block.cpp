/* cf-test
purpose = "Evaluate consteval blocks at namespace and block scope"
clauses = ["expr.reflect", "dcl.pre"]
mode = "run"
result = 42
years = [26]
*/
consteval {
  int a = 42;
  if (a != 42)
    throw 1;
}
int main() {
  consteval { static_assert(^^int != ^^char); }
  return 42;
}
