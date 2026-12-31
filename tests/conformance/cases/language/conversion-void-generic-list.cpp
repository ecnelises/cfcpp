/* cf-test
purpose = "Instantiate an empty braced conversion with a void template argument."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  auto fn = []<class T>() { return T{}; };
  fn.operator()<void>();
  return effects == 0 ? 42 : 1;
}
