/* cf-test
purpose = "The inherited function default and a default template type refer to one binding."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T = int> int f(T n = T(42));
template <typename U> int f(U v) { return v; }
int main() { return f(); }
