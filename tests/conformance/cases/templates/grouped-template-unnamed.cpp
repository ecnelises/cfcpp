/* cf-test
purpose = "An unnamed argument to an ordinary specialization is not a grouped declarator-id."
clauses = ["temp.fct", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> int f(T);
template<> int f<int>(int) { return 42; }
int main() { return f(1); }
