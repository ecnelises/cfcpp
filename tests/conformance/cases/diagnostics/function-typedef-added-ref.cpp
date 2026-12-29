/* cf-test
purpose = "Reject a ref-qualifier added after the member name."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int);

struct A {
  F f &; // cf-fail
};
int main() { return 42; }
