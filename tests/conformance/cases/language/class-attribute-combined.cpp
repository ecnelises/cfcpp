/* cf-test
purpose = "A packed class template may also be declared maybe_unused."
clauses = ["class.pre", "dcl.attr.unused"]
mode = "run"
result = 42
*/
template<class T> struct [[gnu::packed, maybe_unused]] X {
  char a;
  T b = 42;
};
static_assert(sizeof(X<int>) == 5);
int main() { return X<int>{}.b; }
