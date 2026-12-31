/* cf-test
purpose = "Recover class membership for an unscoped enumeration of an instantiated class template."
clauses = ["expr.ref", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Container {
  enum Number : int { answer = 42 };
};
int main() {
  Container<unsigned> c;
  return c.Number::answer;
}
