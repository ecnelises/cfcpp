/* cf-test
purpose = "A grouped operator-function-id denotes a non-member operator template."
clauses = ["temp.fct", "over.oper"]
mode = "run"
result = 42
*/
struct S {
  int x;
};
template<class T> int(operator+)(S a, T b) { return a.x + b; }
int main() { return S{40} + 2; }
