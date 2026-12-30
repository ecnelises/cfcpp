/* cf-test
purpose = "Preserve scopedness across declaration and definition."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
class A {
public:
  enum class E;
};
enum A::E : int { v }; // cf-fail
int main() { return 42; }
