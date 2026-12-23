/* cf-test
purpose = "Distinguish pointers to different union members at the same address"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
constexpr U u{.a = 42};
template <const int *p> int get() { return *p; }
int main() { return &get<&u.a> != &get<&u.b> ? get<&u.a>() : 0; }
