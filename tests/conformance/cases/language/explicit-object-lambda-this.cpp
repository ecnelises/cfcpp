/* cf-test
purpose = "Resolve a captured this expression to the enclosing object"
clauses = ["dcl.fct","expr.prim.lambda.capture","expr.prim.this"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int f() {
    auto g = [this](this auto self) { return this->x; };
    return g();
  }
};
int main() { return S{42}.f(); }
