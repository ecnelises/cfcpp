/* cf-test
purpose = "Reject const added after the declared member name."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int);

struct A {
  F f const; // cf-fail
};
int main() { return 42; }
