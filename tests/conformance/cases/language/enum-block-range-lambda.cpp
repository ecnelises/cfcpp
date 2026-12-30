/* cf-test
purpose = "Ignore semicolons inside a lambda returning a reference to the range."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
int main() {
  int a[2] = {20, 22};
  int n = 0;
  for (int v : ([&]() -> int (&)[2] {
         int i = 0;
         return a;
       }()))
    n += v;
  return n;
}
