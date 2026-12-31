/* cf-test
purpose = "Find the end of a discarded do statement whose body contains a labelled selection."
clauses = ["stmt.if", "stmt.switch"]
mode = "run"
result = 42
*/
template <class T> int probe() {
  int n = 0;
  if constexpr (sizeof(T) > 0)
    n = 42;
  else
    do
      switch (0)
      case 0:
      default:
        if (true)
          ;
        else
          n = 1;
    while (false);
  return n;
}
int main() { return probe<int>(); }
