/* cf-test
purpose = "A non-deduced use of an invalid argument diagnoses the reference operator inside the selected alias."
clauses = ["temp.alias", "dcl.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
template<class T> using Ref = T &; // cf-fail
template<class T> using Alias = Ref<T>;
template<class X, class Y> using Choose = Y;
template<class T> using Checked = Choose<Alias<T>, int>;
Checked<void> n;
int main() { return 42; }
