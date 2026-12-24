/* cf-test
purpose = "Keep a parameter annotation separate from an ordinary default argument."
clauses = ["temp.deduct.call", "dcl.attr.grammar"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int f(T n[[= 42]], int k = 2);
template <class U> int f(U x, int i) { return x + i; }
int main() { return f(40); }
