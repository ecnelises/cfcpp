/* cf-test
purpose = "Avoid instantiating the accessor body on success."
clauses = ["dcl.pre", "expr.context"]
mode = "run"
result = 42
years = [26]
*/
struct M {
  template <class T = void> int size() {
    static_assert(sizeof(T) == 1);
    return 0;
  }
  const char *data();
};
static_assert(true, M{});
int main() { return 42; }
