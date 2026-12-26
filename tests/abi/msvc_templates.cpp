// Compile the explicit instantiations and their callers with different
// compilers. Both directions need the same template names and calling ABI.
namespace family {
struct Pair {
  int first;
  int second;
};
enum class Bias : unsigned short { high = 42 };

template<class T, int N = 2> struct Box {
  T value;
  static int calls;
  T adjust(T extra) const;
  static T shift(T v);
};
#ifdef PROVIDER
template<class T, int N> int Box<T, N>::calls = 41;
template<class T, int N> T Box<T, N>::adjust(T extra) const {
  ++calls;
  return value + extra + N;
}
template<class T, int N> T Box<T, N>::shift(T v) { return v - N; }
#endif
template<class T> T echo(T x) { return x; }
template<class T> int pick(T x) { return x + 1; }
template<class T> int pick(T *x) { return *x + 2; }
template<class T, class U> int combine(const T &x, const U &y) {
  return x.first + y.second;
}
template<int N> int add(int v) { return v + N; }
template<auto N> int number() { return int(N); }
template<Bias B> int bias() { return int(B); }
template<class... Ts> int arity() { return sizeof...(Ts); }
template<int... Ns> int count() { return sizeof...(Ns); }
template<class T> int bytes() { return sizeof(T); }

#ifdef PROVIDER
#define INSTANCE template
#else
#define INSTANCE extern template
#endif

INSTANCE struct Box<int>;
INSTANCE int echo<int>(int);
INSTANCE Pair echo<Pair>(Pair);
INSTANCE Box<int> echo<Box<int>>(Box<int>);
INSTANCE int pick<int>(int);
INSTANCE int pick<int>(int *);
INSTANCE int combine<Pair, Pair>(const Pair &, const Pair &);
INSTANCE int add<0>(int);
INSTANCE int add<-42>(int);
INSTANCE int add<42>(int);
INSTANCE int number<42>();
INSTANCE int number<42u>();
INSTANCE int bias<Bias::high>();
INSTANCE int arity<>();
INSTANCE int arity<int, Pair, Box<int>>();
INSTANCE int count<>();
INSTANCE int count<1, 2>();
INSTANCE int bytes<const int>();
INSTANCE int bytes<int[3]>();

Box<Box<int>, 16> wrap(Box<int>);
int twice(Box<int>, Box<int>);
#ifdef PROVIDER
Box<Box<int>, 16> wrap(Box<int> v) { return {v}; }
int twice(Box<int> a, Box<int> b) { return a.value + b.value; }
#endif
} // namespace family

#ifndef PROVIDER
int main() {
  using namespace family;
  int n = 40;
  if (pick(n) != 41 || pick(&n) != 42 || echo(n) != n)
    return 1;
  Box<int> a{20};
  Box<int> b = echo(a);
  if (a.adjust(b.value) != 42 || Box<int>::shift(44) != 42)
    return 2;
  if (Box<int>::calls != 42)
    return 9;
  if (wrap(a).value.value != 20 || twice(a, Box<int>{22}) != 42)
    return 3;
  Pair p = echo(Pair{13, 29});
  if (combine(p, p) != 42)
    return 4;
  if (add<0>(42) != 42 || add<-42>(84) != 42 || add<42>(0) != 42)
    return 5;
  if (number<42>() != 42 || number<42u>() != 42 || bias<Bias::high>() != 42)
    return 6;
  if (arity<>() != 0 || arity<int, Pair, Box<int>>() != 3 ||
      count<>() != 0 || count<1, 2>() != 2)
    return 7;
  if (bytes<const int>() != 4 || bytes<int[3]>() != 12)
    return 8;
  return 42;
}
#endif
