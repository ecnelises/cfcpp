/* cf-test
purpose = "Deduce a generic lambda argument and read the enclosing object."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct X {
  int n = 40;
  int result = [&](auto a) { return n + a; }(2);
};
int main() { return X{}.result; }
