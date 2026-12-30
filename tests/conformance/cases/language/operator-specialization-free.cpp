/* cf-test
purpose = "Give an explicit argument for a nonmember operator template."
clauses = ["temp.expl.spec", "over.oper"]
mode = "run"
result = 42
*/
struct X {};
template<class T> int operator+(X, T) { return 1; }
template<> int operator+ <int>(X, int) { return 42; }
int main() { return X{} + 1; }
