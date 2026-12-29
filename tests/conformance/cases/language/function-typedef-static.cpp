/* cf-test
purpose = "Define a static member declared by a typedef."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int Op(int);
struct X {
  static Op plus;
};
int X::plus(int i) { return i + 2; }
int main() { return X::plus(40); }
