/* cf-test
purpose = "Reject unsatisfied associated constraints."
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template"
*/
template<class T>
  requires(sizeof(T) > 8)
T v = 42;
template int v<int>; // cf-fail
int main() { return 42; }
