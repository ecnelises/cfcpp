/* cf-test
purpose = "A forward declaration hides an outer class name"
clauses = ["basic.lookup.elab", "dcl.type.elab", "namespace.def"]
mode = "run"
result = 42
*/
namespace Outer {
struct Token {
  char value;
};
namespace Inner {
struct Token;
Token *address();
struct Token {
  int code;
};
Token local{42};
Token *address() { return &local; }
} // namespace Inner
} // namespace Outer
int main() { return Outer::Inner::address()->code; }
