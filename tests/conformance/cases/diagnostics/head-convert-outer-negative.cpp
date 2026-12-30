/* cf-test
purpose = "Check narrowing from an enclosing short argument on alias application."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<unsigned N> struct X {};
template<class T, template<T> class C> using A = C<-1>; // cf-fail
int main() {
  A<short, X> a;
  return sizeof(a);
}
