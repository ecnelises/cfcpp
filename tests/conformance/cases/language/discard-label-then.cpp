/* cf-test
purpose = "Match the outer else after a discarded switch with chained labels."
clauses = ["stmt.if", "stmt.switch"]
mode = "run"
result = 42
*/
template <class T> int probe() {
  int n = 0;
  if constexpr (sizeof(T) == 0)
    switch (0)
    case 0:
    default:
      if (true)
        ;
      else
        n = T::value;
  else
    n = 42;
  return n;
}
int main() { return probe<int>(); }
