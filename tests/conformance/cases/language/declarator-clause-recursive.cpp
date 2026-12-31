/* cf-test
purpose = "Recognize a nested call in a parameter-shaped initializer."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
int read(int i) { return i; }
struct Number {
  int n;
};
struct Result {
  Number number;
};
int main() {
  int value = 42;
  Result result(Number(read(read(value))));
  return result.number.n;
}
