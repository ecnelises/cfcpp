/* cf-test
purpose = "Preserve union field identity through a constexpr member pointer template argument"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
template <int U::*p> int f() {
  U u{.b = 42};
  return u.*p;
}
constexpr int U::*ptr = &U::b;
int main() {
  return &f<&U::b> == &f<ptr> && &f<ptr> != &f<&U::a> ? f<ptr>() : 0;
}
