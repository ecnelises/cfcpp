/* cf-test
purpose = "An empty trailing function parameter pack is deduced when compared with a nullary signature."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class R, class... As> int f(R(*)(As...)) { return 1; }
template<class R> int f(R(*)()) { return 42; }
int g() { return 0; }
int main() { return f(g); }
