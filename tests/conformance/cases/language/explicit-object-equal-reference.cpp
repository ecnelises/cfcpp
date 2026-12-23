/* cf-test
purpose = "Synthesize equality on two const references"
clauses = ["dcl.fct","class.compare.default"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  bool operator==(this const S &, const S &) = default;
};
int main() { return S{40} == S{40} ? 42 : 0; }
