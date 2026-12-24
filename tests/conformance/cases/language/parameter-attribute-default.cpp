/* cf-test
purpose = "Preserve default argument positions after removing attributes for deduction."
clauses = ["temp.deduct.call", "temp.over.link"]
mode = "run"
result = 42
*/
template <class T> int f([[maybe_unused]] T n, T k [[maybe_unused]] = T(2));
template <class U> int f(U a, U b) { return a + b; }
int main() { return f(40); }
