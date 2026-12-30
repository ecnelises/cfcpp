/* cf-test
purpose = "Skip a dependent discarded declaration within a template-local class method."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int g() {
  struct L {
    int f() {
      if constexpr (false) {
        typename T::U u;
      }
      return 42;
    }
  };
  return L{}.f();
}
int main() { return g<int>(); }
