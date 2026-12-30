/* cf-test
purpose = "Reject a qualified opaque declaration without specialization."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.name"
*/
struct A {
  enum class E;
};
enum class A::E; // cf-fail
int main() { return 42; }
