/* cf-test
purpose = "Do not rank by-value binding above a const rvalue reference"
clauses = ["dcl.fct","over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
years = [23,26]
*/
struct S {
  int f(this S) { return 0; }
  int f(this const S &&) { return 1; }
};
int main() { return S{}.f(); } // cf-fail
