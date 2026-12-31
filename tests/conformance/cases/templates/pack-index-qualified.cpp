/* cf-test
purpose = "Support C++26 pack indexing and splices in qualified member access, member pointers, local declarations, explicit destructors, and statement starts."
clauses = ["temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
#include <new>

struct A {
  static inline int v = 1;
  static constexpr int f() { return 1; }
  template <int N> static constexpr int t() { return N; }
  enum E { X = 1 };
  int x = 1;
  int field = 0;
  using type = char;
  template <class U> using Rebind = U *;
};

struct B {
  static inline int v = 2;
  static constexpr int f() { return 4; }
  template <int N> static constexpr int t() { return N + 2; }
  enum E { X = 5 };
  int x = 6;
  int field = 7;
  using type = int;
  template <class U> struct Rebind {
    U val;
  };
};

struct CountDtor {
  int *count;
  constexpr ~CountDtor() {
    if (count)
      ++(*count);
  }
};

template <class... Ts> constexpr int read_static_val() { return Ts...[1]::v; }
template <class... Ts> constexpr int read_static_fn() { return Ts...[1]::f(); }
template <class... Ts> constexpr int read_static_tmpl() {
  return Ts...[1]::template t<3>();
}
template <class... Ts> constexpr int read_enum() { return Ts...[1]::X; }

template <class... Ts> constexpr int read_member_ptr(Ts...[1] b) {
  auto p = &Ts...[1]::field;
  int Ts...[1]::*q = &Ts...[1]::field;
  return b.*p + b.*q;
}

template <class... Ts> constexpr int local_decls() {
  Ts...[2] a = 2;
  Ts...[2] *pa = &a;
  typename Ts...[1]::type b = 3;
  using Element = Ts...[1]::type;
  Element c = 4;
  typename Ts...[1]::template Rebind<int> r{5};
  return *pa + b + c + r.val;
}

template <class... Ts> struct Derived : Ts... {
  constexpr int get() const { return Ts...[1]::x; }
};

template <class... Ts> void assign_static(int n) { Ts...[1]::v = n; }
template <class... Ts> int call_stmt() {
  Ts...[1]::f();
  return Ts...[1]::f();
}

template <class... Ts> constexpr int brace_cast_stmt() {
  Ts...[1]{1};
  return 1;
}

template <class... Ts> constexpr int explicit_dtor() {
  int count = 0;
  {
    Ts...[0] obj{&count};
    obj.~Ts...[0]();
    new (&obj) Ts...[0]{&count};
  }
  return count;
}

template <class T> constexpr int decltype_and_splice(T t) {
  typename decltype(t)::type x = 1;
  typename [:^^T:]::type y = 2;
  auto mp = &[:^^B:]::field;
  int [:^^B:]::*mq = &[:^^B:]::field;
  B b;
  return x + y + (b.*mp - 7) + (b.*mq - 7);
}

static_assert(read_static_fn<A, B>() == 4);
static_assert(read_static_tmpl<A, B>() == 5);
static_assert(read_enum<A, B>() == 5);
static_assert(read_member_ptr<A, B>(B{}) == 14);
static_assert(local_decls<A, B, int>() == 14);
static_assert(Derived<A, B>{}.get() == 6);
static_assert(brace_cast_stmt<int, B>() == 1);
static_assert(explicit_dtor<CountDtor>() == 2);
static_assert(decltype_and_splice(B{}) == 3);

int main() {
  assign_static<A, B>(3);
  int sv = read_static_val<A, B>();
  // 3 + 4 + 5 + 5 + 14 + 6 + 4 + 1 = 42
  return sv + call_stmt<A, B>() + read_static_tmpl<A, B>() +
         read_enum<A, B>() + (read_member_ptr<A, B>(B{}) - 14) +
         (local_decls<A, B, int>() - 14) + Derived<A, B>{}.get() +
         (explicit_dtor<CountDtor>() - 2) + (decltype_and_splice(B{}) - 3) +
         brace_cast_stmt<int, B>() + 18;
}
