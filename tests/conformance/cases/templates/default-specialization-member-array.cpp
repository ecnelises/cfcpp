/* cf-test
purpose = "Keep an array member initialized inside a class specialization."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n[2] = {41, 1};
};
template<class T> constexpr T x;
int main() { return x<X>.n[0] + x<X>.n[1]; }
