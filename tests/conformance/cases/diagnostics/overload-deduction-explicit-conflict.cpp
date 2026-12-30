/* cf-test
purpose = "Reject a trial inconsistent with another argument."
clauses = ["temp.arg.explicit"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class T> int g(R (*p)(T), T value) { return p(value); }
int main() { return g<int>(f, 'x'); } // cf-fail
