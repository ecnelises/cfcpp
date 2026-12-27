// Use declarations from the other compiler, including address arguments
// whose decorated referents share a template-id's back-reference tables.
namespace sample {
struct Item { int n; };
struct Holder {
  static int n;
  static int inc(int);
};
extern int left;
extern int right;
int plus(int);
int one(Item);
int two(Item);
int answer() noexcept;

template<int *P> int load() { return P ? *P : 42; }
template<int &R> int read() { return R; }
template<auto &R> int read_auto() { return R; }
template<int (*F)(int)> int apply() { return F ? F(41) : 42; }
template<decltype(nullptr) N> int null_tag() { return 42; }
template<auto V> int tag() { return 42; }
template<int *A, int *B> int sum() { return *A + *B; }
template<auto A, auto B> int calls(Item i) { return A(i) + B(i); }
template<double D> int scale() { return int(D * 4); }
template<float F> int scale_float() { return int(F * 4); }
template<int *P> struct Address {};
int use(Address<&left>);

#ifdef PROVIDER
int left = 21;
int right = 22;
int Holder::n = 42;
int Holder::inc(int n) { return n + 1; }
int plus(int n) { return n + 1; }
int one(Item i) { return i.n; }
int two(Item i) { return i.n + 2; }
int answer() noexcept { return 42; }
int use(Address<&left>) { return 42; }
#define INSTANCE template
#else
#define INSTANCE extern template
#endif

INSTANCE int load<&left>();
INSTANCE int load<&Holder::n>();
INSTANCE int load<nullptr>();
INSTANCE int read<left>();
INSTANCE int read_auto<right>();
INSTANCE int apply<&plus>();
INSTANCE int apply<&Holder::inc>();
INSTANCE int apply<nullptr>();
INSTANCE int null_tag<nullptr>();
INSTANCE int tag<&left>();
INSTANCE int tag<&answer>();
INSTANCE int tag<nullptr>();
INSTANCE int tag<static_cast<int *>(nullptr)>();
INSTANCE int tag<1.5f>();
INSTANCE int tag<-0.0>();
INSTANCE int sum<&left, &right>();
INSTANCE int sum<&left, &left>();
INSTANCE int calls<&one, &two>(Item);
INSTANCE int scale<10.5>();
INSTANCE int scale_float<-10.5f>();
} // namespace sample

#ifndef PROVIDER
int main() {
  using namespace sample;
  if (load<&left>() != 21 || load<&Holder::n>() != 42 || load<nullptr>() != 42)
    return 1;
  if (read<left>() != 21 || read_auto<right>() != 22)
    return 2;
  if (apply<&plus>() != 42 || apply<&Holder::inc>() != 42 ||
      apply<nullptr>() != 42 || null_tag<nullptr>() != 42)
    return 3;
  if (tag<&left>() != 42 || tag<&answer>() != 42 || tag<nullptr>() != 42 ||
      tag<static_cast<int *>(nullptr)>() != 42)
    return 4;
  if (sum<&left, &right>() != 43 || sum<&left, &left>() != 42 ||
      calls<&one, &two>(Item{20}) != 42)
    return 5;
  if (scale<10.5>() != 42 || scale_float<-10.5f>() != -42 ||
      tag<1.5f>() != 42 || tag<-0.0>() != 42)
    return 6;
  return use(Address<&left>{});
}
#endif
