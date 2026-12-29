/* cf-test
purpose = "Introduce a parameter type from a member declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(class S &s);
};
S *q;
int main() { return q == nullptr ? 42 : 0; }
