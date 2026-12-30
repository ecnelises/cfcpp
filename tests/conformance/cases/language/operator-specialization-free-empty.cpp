/* cf-test
purpose = "Deduce from the signature after a nonmember operator template-id."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct X {};
template<class T> int operator+(X, T) { return 1; }
template<> int operator+ <>(X, int) { return 42; }
int main() { return X{} + 1; }
