/* cf-test
purpose = "Refer to a class introduced by the default of a function template."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T = class S> int f() { return sizeof(T); }
S *s;
struct S {
  char x[42];
};
int main() { return f(); }
