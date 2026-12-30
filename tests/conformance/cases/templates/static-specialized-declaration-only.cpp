/* cf-test
purpose = "Use only the type of a declared specialization with no storage definition."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
};
template<> int A<int>::n;
int main() { return sizeof(A<int>::n) + 38; }
