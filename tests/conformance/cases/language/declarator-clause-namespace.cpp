/* cf-test
purpose = "Recognize a namespace-qualified call with a value argument."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
namespace api {
int read(int n) { return n + 2; }
} // namespace api
struct Number {
  int n;
};
struct Result {
  Number number;
};
int main() {
  int value = 40;
  Result result(Number(api::read(value)));
  return result.number.n;
}
