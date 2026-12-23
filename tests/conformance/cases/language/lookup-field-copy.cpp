/* cf-test
purpose = "A copy of the enclosing object contains a separate inherited field."
clauses = ["class.member.lookup", "basic.lookup.unqual", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int n = 9;
struct Base {
  int n = 21;
};
struct D : Base {
  int f() {
    auto copy = [*this]() mutable { return ++n; };
    return copy() + n - 1;
  }
};
int main() { return D{}.f(); }
