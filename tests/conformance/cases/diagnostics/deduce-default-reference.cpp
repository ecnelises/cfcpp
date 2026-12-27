/* cf-test
purpose = "A distinct object with the same constant value cannot match an omitted reference template argument."
clauses = ["temp.deduct.type", "temp.type", "temp.arg.nontype"]
mode = "diagnose"
code = "E.overload.none"
*/
constexpr int first = 7, second = 7;
template<class T, const int& R = first> struct X {};
template<class T> int pick(X<T>) { return 1; }
int main() { return pick(X<int, second>{}); } // cf-fail
