// Exercise both best-case representations of a pointer to member function
// in a template-id. Either compiler can provide the explicit instantiations.
namespace sample {
struct First {
  int x;
  int y;
  int add(int n) const { return x + n; }
  int subtract(int n) const { return y - n; }
  int read() const noexcept { return y; }
};
struct Second { int z; };
struct Both : First, Second {
  int value;
  int increase(int n) const { return value + n; }
};

template<int First::*P> int field(const First &obj) { return obj.*P; }
template<int (First::*P)(int) const> int call(const First &obj) {
  return P ? (obj.*P)(2) : -1;
}
template<int (Both::*P)(int) const> int multiple(const Both &obj) {
  return P ? (obj.*P)(1) : -2;
}
template<auto P, class T> int read_field(const T &obj) { return obj.*P; }
template<auto P> int read_method(const First &obj) { return (obj.*P)(); }
template<auto P, auto Q> int sum(const First &obj) {
  return (obj.*P)(2) + (obj.*Q)(1);
}
template<auto P> struct Key {};
int index(Key<&Both::increase>);
int index(Key<&First::y>);

#ifdef PROVIDER
int index(Key<&Both::increase>) { return 17; }
int index(Key<&First::y>) { return 25; }
#define INSTANCE template
#else
#define INSTANCE extern template
#endif
INSTANCE int field<&First::x>(const First &);
INSTANCE int field<&First::y>(const First &);
INSTANCE int call<&First::add>(const First &);
INSTANCE int call<&First::subtract>(const First &);
INSTANCE int call<nullptr>(const First &);
INSTANCE int multiple<&Both::increase>(const Both &);
INSTANCE int multiple<nullptr>(const Both &);
INSTANCE int read_field<&First::x, First>(const First &);
INSTANCE int read_field<&Both::value, Both>(const Both &);
INSTANCE int read_method<&First::read>(const First &);
INSTANCE int sum<&First::add, &First::subtract>(const First &);
INSTANCE int sum<&First::add, &First::add>(const First &);
} // namespace sample

#ifndef PROVIDER
int main() {
  using namespace sample;
  First a{12, 29};
  Both b{{1, 2}, {3}, 41};
  if (field<&First::x>(a) != 12 || field<&First::y>(a) != 29)
    return 1;
  if (call<&First::add>(a) != 14 || call<&First::subtract>(a) != 27 ||
      call<nullptr>(a) != -1)
    return 2;
  if (multiple<&Both::increase>(b) != 42 || multiple<nullptr>(b) != -2)
    return 3;
  if (read_field<&First::x>(a) != 12 || read_field<&Both::value>(b) != 41 ||
      read_method<&First::read>(a) != 29)
    return 4;
  if (sum<&First::add, &First::subtract>(a) != 42 ||
      sum<&First::add, &First::add>(a) != 27)
    return 5;
  return index(Key<&Both::increase>{}) + index(Key<&First::y>{});
}
#endif
