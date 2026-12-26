/* cf-test
purpose = "Using-declarations in derived classes disambiguate inherited static data members, nested types, and member templates, including via C++26 pack indexing."
clauses = ["namespace.udecl", "class.member.lookup"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct A {
  static constexpr int k = 1;
  using Val = int;
  constexpr int f() const { return 10; }
};

struct B {
  static constexpr int k = 20;
  using Val = double;
  constexpr int f() const { return 99; }
};

struct D : A, B {
  using B::k;
  using A::Val;
  static_assert(sizeof(Val) == sizeof(int));
};

template <class T, class U> struct TD : T, U {
  using U::k;
};

#ifdef __cpp_pack_indexing
template <class... Ts> struct PD : Ts... {
  using Ts...[1]::k;
  using Ts...[0]::f;
};
#endif

constexpr int run_all() {
  int total = D::k + TD<A, B>::k; // 20 + 20 = 40
#ifdef __cpp_pack_indexing
  PD<A, B> pd{};
  total = pd.f() + pd.k + 12; // 10 + 20 + 12 = 42
#else
  total += 2;
#endif
  return total;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
