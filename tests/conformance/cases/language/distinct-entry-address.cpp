/* cf-test
purpose = "Specializations with identical code still denote different functions"
clauses = ["expr.eq","basic.def.odr"]
mode = "run"
result = 42
hosted = false
*/
template <int> int answer() { return 42; }
int main() {
  return &answer<1> != &answer<2> && &answer<1> == &answer<1> ? answer<2>() : 0;
}
