/* cf-test
purpose = "A block variable and a local type both hide members of the base class."
clauses = ["class.member.lookup", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Base {
  int value = 1;
  int Type = 0;
};
struct A : Base {
  int read() {
    using Type = int;
    Type value = 42;
    return value;
  }
};
int main() { return A{}.read(); }
