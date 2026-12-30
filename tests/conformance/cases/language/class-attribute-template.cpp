/* cf-test
purpose = "A class template retains the packed layout of its specializations."
clauses = ["class.pre", "temp.class"]
mode = "run"
result = 42
*/
template<class T> struct [[gnu::packed]] X {
  char a;
  T b;
};
static_assert(sizeof(X<int>) == 5);
int main() { return 42; }
