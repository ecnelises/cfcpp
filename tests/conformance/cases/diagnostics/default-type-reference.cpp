/* cf-test
purpose = "An ordinary use forces the invalid default even when the alias body discards it."
clauses = ["temp.param", "temp.arg", "temp.alias", "dcl.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
template<class A, class B = A &> using Discard = int; // cf-fail
template<class X> using Select = Discard<X>;
Select<void> n;
int main() { return 42; }
