/* cf-test
purpose = "Equivalent alias redeclarations identify parameters by position and collect defaults"
clauses = ["temp.alias", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class U> using Select = T;
template<class U, class T = int> using Select = U;
int main() {
  Select<int> i = 42;
  return i;
}
