/* cf-test
purpose = "Synthesize equality on two by-value parameters"
clauses = ["dcl.fct","class.compare.default"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  bool operator==(this S, S) = default;
};
int main() { return S{10} == S{10} ? 42 : 0; }
