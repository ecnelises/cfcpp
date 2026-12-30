/* cf-test
purpose = "Use an already selected explicit function specialization."
clauses = ["temp.arg.explicit", "over.over"]
mode = "run"
result = 42
*/
template<class U> U f(U x) { return x + 1; }
void f();
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f<int>); }
