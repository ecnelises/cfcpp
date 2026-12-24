/* cf-test
purpose = "Allow an annotation on a template function parameter."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int f(T n [[indeterminate]]) { return n; }
int main() { return f(42); }
