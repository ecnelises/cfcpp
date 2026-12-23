/* cf-test
purpose = "A class template can have a default constructor taking a default argument"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  int n;
  S(int x = sizeof(T)) : n(x) {}
};
int main() {
  S<int> a;
  return 38 + a.n;
}
