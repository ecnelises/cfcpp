/* cf-test
purpose = "Form a pointer to a non-static member function through the substituted qualifier."
clauses = ["module.reach", "temp.dep", "temp.inst"]
units = ["units/semantic_qualified_fn.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_fn;
int main() {
  M<int> obj{42};
  return (obj.*get<int>())();
}
