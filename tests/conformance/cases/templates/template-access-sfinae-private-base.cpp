/* cf-test
purpose = "A member type inherited through a private base fails substitution in defaults, return types, and requires-expressions."
clauses = ["class.access", "temp.deduct", "class.access.base", "expr.prim.req.type"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct Base {
  using Word = int;
};
class Derived : Base {};
template <class T> concept HasWord = requires { typename T::Word; };
static_assert(!HasWord<Derived>);
template <class T, class = typename T::Word> int pick_default(int) { return 1; }
template <class T> int pick_default(...) { return 20; }
template <class T> typename T::Word pick_ret(int) { return 1; }
template <class T> int pick_ret(...) { return 22; }
int main() { return pick_default<Derived>(0) + pick_ret<Derived>(0); }
