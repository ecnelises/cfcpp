/* cf-test
purpose = "Preserve ADL calls, C++20 ADL template calls, locals, and block using-directives during definition-time checking."
clauses = ["temp.res", "temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace adl {
struct Token {
  int value;
};
int helper(Token t) { return t.value; }
template <int K> int tag(Token t) { return t.value + K; }
} // namespace adl

namespace extra {
constexpr int bonus = 2;
}

template <class T> int run_adl(T t) {
  auto first = helper(t);
  return first;
}

template <class T> int run_tag(T t) { return tag<2>(t); }

template <class T> int run_using(T t) {
  using namespace extra;
  return t.value + bonus;
}

int main() {
  adl::Token tok{20};
  return run_adl(tok) + run_tag(tok) == 42 ? run_using(tok) + 20 : 1;
}
