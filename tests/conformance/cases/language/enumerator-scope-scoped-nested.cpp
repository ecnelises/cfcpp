/* cf-test
purpose = "Name a member of a nested enum class through both types."
clauses = ["dcl.enum", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct C {
  enum class E : int { x = 40, y = C::E::x + 2 };
};
int main() { return int(C::E::y); }
