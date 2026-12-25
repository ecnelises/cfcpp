/* cf-test
purpose = "A qualified conversion definition of a specialized class retains its object type."
clauses = ["temp.expl.spec", "class.conv.fct"]
mode = "run"
result = 42
*/
template<class> struct Number;
template<> struct Number<char> { int n; operator int() const; };
Number<char>::operator int() const { return n; }
int main() { Number<char> n{42}; return n; }
