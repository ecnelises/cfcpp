/* cf-test
purpose = "Keep the scope of a constructor default when instantiating the class."
clauses = ["dcl.fct.default", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  enum class E { v = 42 } E;
  S(enum E E = E::v) : E(E) {}
};
int main() { return int(S<int>{}.E); }
