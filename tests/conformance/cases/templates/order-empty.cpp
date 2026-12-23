/* cf-test
purpose = "Prefer a fixed leading parameter to a pack covering the whole argument list"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class... Ts> int pick(Ts...) { return 0; }
template <class T, class... Ts> int pick(T, Ts...) { return 42; }
int main() { return pick(1, 2); }
