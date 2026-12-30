/* cf-test
purpose = "Look up a class member inside a scoped enumeration initializer."
clauses = ["dcl.enum", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  enum class E;
  static constexpr int n = 42;
};
enum class A::E { v = n };
int main() { return int(A::E::v); }
