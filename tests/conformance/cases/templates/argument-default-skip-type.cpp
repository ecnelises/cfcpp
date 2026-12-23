/* cf-test
purpose = "Supplying the last argument avoids instantiating a dependent type"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T, int y = sizeof(typename T::no_such_type)) {
  return y;
}
int main() { return f(0, 42); }
