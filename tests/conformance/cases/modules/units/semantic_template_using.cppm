export module semantic_template_using;

export template <class T> struct Base {
  using value_type = T;
protected:
  T x = 0;
  constexpr T read() const { return x; }
  template <class U> constexpr T read(U n) const { return x + n; }
public:
  constexpr Base(T a, T b = 3) : x(a + b) {}
  constexpr T calc(T n) const { return x + n; }
};

export template <class T> struct Derived : Base<T> {
public:
  using Base<T>::Base;
  using Base<T>::x;
  using Base<T>::read;
  using Base<T>::calc;
  using typename Base<T>::value_type;
  constexpr T calc(T a, T b) const { return this->x + a + b; }
};

export template <class B> struct Wrap : B {
public:
  using B::x;
  using B::read;
};

export template <class E> struct NamedValue {
  using E::red;
};
