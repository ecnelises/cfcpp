/* cf-test
purpose = "Expand a renamed parameter pack when the definition appears after its call."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> int sum(T...);
int main() { return sum(8, 2, 32); }
template <class... X> int sum(X... x) { return (x + ...); }
