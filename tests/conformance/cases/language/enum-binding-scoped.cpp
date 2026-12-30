/* cf-test
purpose = "Name a scoped member enumeration with an elaborated type."
clauses = ["dcl.type.elab", "dcl.enum"]
mode = "run"
result = 42
*/
struct A {
  enum class E { v = 42 };
};
enum A::E read() { return A::E::v; }
int main() { return int(read()); }
