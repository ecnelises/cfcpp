/* cf-test
purpose = "Initialize an object declared with a class-key and an explicit template-id."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n;
};
struct X<int> a{42};
int main() { return a.n; }
