/* cf-test
purpose = "Parenthesized initialization of a scalar local cannot consume multiple expanded arguments."
clauses = ["dcl.init", "temp.variadic", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T, class... Args> int get(Args... args) {
  T item(args...); // cf-fail
  return item;
}
int main() { return get<int>(40, 2); }
