/* cf-test
purpose = "A parenthesized list of type names declares an adjusted function parameter"
clauses = ["dcl.ambig.res","dcl.fct"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int n;
};
using Param = int;
A sum(int a, int b) { return {a + b}; }
int apply(A(Param, Param));
int apply(A (*fn)(int, int)) { return fn(20, 22).n; }
int main() { return apply(sum); }
