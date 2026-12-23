/* cf-test
purpose = "Bind a derived lvalue directly to the base subobject reference"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct B {};
struct D : B {};
int f(const B &) { return 42; }
int f(B &&) { return 1; }
int main() {
  D d{};
  return f(d);
}
