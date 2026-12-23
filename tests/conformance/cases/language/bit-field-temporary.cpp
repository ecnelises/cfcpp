/* cf-test
purpose = "An xvalue bit-field of a temporary is converted to its stored value."
clauses = ["class.bit","conv.lval"]
mode = "run"
result = 42
*/
struct X {
  unsigned a : 3, b : 6;
};
int main() { return X{1, 42}.b; }
