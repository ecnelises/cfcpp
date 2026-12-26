/* cf-test
purpose = "Support bare type-splice local declarations in Parser::decl_start()"
clauses = ["basic.splice", "stmt.ambig"]
mode = "run"
result = 0
years = [26]
*/
#include <meta>

struct Pair {
  int a;
  int b;
};

template <class T> struct Box {
  T value;
  constexpr Box(T v) : value(v) {}
};

template <std::meta::info... Rs> constexpr int pick_first() {
  [:Rs...[0]:] v = 7;
  return v;
}

constexpr int bump(int &x) {
  x += 3;
  return x;
}

int g = 1;

constexpr int test_local_decls() {
  [:^^int:] x = 5;
  [:^^int:] *p = &x;
  [:^^int:] &r = x;
  [:^^int:] arr[2] = {1, 2};
  [:^^int:] const c = 9;
  [:^^Box:] b{42};
  [:^^bump:](r);
  [:^^Pair:]{1, 2};
  (void)[:^^Pair:]{3, 4};
  return *p + arr[0] + arr[1] + c + b.value + pick_first<^^int, ^^double>();
}

static_assert(test_local_decls() == 8 + 1 + 2 + 9 + 42 + 7);

int main() {
  [:^^int:] x = 5;
  [:^^int:] *p = &x;
  [:^^int:] &r = x;
  [:^^int:] arr[2] = {1, 2};
  [:^^int:] const c = 9;
  [:^^Box:] b{42};
  [:^^bump:](r);
  [:^^g:] = 10;
  [:^^g:] * 2;
  [:^^Pair:]{1, 2};
  (void)[:^^Pair:]{3, 4};
  int sum = *p + arr[0] + arr[1] + c + b.value + pick_first<^^int, ^^double>();
  return (sum == 69 && g == 10) ? 0 : 1;
}
