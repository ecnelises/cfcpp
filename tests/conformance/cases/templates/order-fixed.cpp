/* cf-test
purpose = "Deduce a fixed argument type in only one direction"
clauses = ["temp.func.order","temp.deduct.partial","over.ics.rank"]
mode = "run"
result = 42
*/
template <class T, class U> int pick(T, U) { return 0; }
template <class T> int pick(T, int) { return 42; }
int main() { return pick(1, 2); }
