/* cf-test
purpose = "Fold a pack introduced after a grouped function name."
clauses = ["dcl.meaning", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> int(sum)(T... a) { return (a + ...); }
int main() { return sum(1, 2, 39); }
