/* cf-test
purpose = "All function templates require at least two arguments."
clauses = ["over.match.viable", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> int pick(T, int);
int main() { return pick(1); } // cf-fail
