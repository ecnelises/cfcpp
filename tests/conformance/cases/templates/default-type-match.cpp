/* cf-test
purpose = "An omitted class argument in a deduction pattern matches only the instantiated default."
clauses = ["temp.param", "temp.arg", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T, class U = T *> struct Tag {};
template<class T> int score(Tag<T>) { return 40; }
int score(...) { return 2; }
int main() { return score(Tag<int>{}) + score(Tag<int, char *>{}); }
