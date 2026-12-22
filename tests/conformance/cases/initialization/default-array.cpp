/* cf-test
purpose = "Each element of a default-initialized automatic array evaluates its member initializer."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
*/
int count;
struct T {
  int n = ++count;
};
int main() {
  T a[42];
  return a[41].n;
}
