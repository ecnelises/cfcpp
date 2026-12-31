/* cf-test
purpose = "Evaluate a braced conversion after expanding an empty pack."
clauses = ["expr.type.conv", "temp.variadic"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  []<class... T>(T... v) { return void{v...}; }();
  return effects == 0 ? 42 : 1;
}
