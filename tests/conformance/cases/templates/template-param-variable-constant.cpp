/* cf-test
purpose = "Bind a variable template with a constant parameter."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
*/
template <int I> constexpr int val = I * 7;
template <template <int> auto V> int f() { return V<6>; }
int main() { return f<val>(); }
