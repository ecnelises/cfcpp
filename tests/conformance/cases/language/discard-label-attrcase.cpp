/* cf-test
purpose = "Consume attributes and labels on a discarded substatement."
clauses = ["stmt.if", "stmt.switch"]
mode = "run"
result = 42
*/
template <class T> int probe() {
  int n = 0;
  if constexpr (sizeof(T) > 0)
    n = 42;
  else
    switch (0)
    [[likely]] case 0:
    default:
      if (true)
        ;
      else
        n = 1;
  return n;
}
int main() { return probe<int>(); }
