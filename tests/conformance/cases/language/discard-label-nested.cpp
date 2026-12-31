/* cf-test
purpose = "Keep all nested alternatives in the discarded switch."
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
    case 0:
      if (false)
        n = 1;
      else if (false)
        n = 2;
      else
        n = 3;
  return n;
}
int main() { return probe<int>(); }
