/* cf-test
purpose = "An enumerator does not need an implicit object conversion through a repeated base."
clauses = ["expr.ref", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Root { enum Kind { value = 42 }; };
struct Left : Root {};
struct Right : Root {};
struct Derived : Left, Right {};
int main() { return Derived{}.Kind::value; }
