/* cf-test
purpose = "Supplying an argument avoids instantiating a missing dependent function"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T, int n = T::missing()) { return n; }
int main() { return f(0, 42); }
