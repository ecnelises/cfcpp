/* cf-test
purpose = "A template splice names the primary class template"
clauses = ["expr.reflect", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct S {
  T x;
};
constexpr auto r = ^^S;
using X = [:r:]<int>;
int main() {
  X a{42};
  return a.x;
}
