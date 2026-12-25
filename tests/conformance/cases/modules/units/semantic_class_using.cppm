export module semantic_class_using;

export struct Base {
protected:
  int x = 0;
  int secret = 99;
  int read() const;

public:
  constexpr Base(int a, int b = 3);
  int calc(int n) const;
};

export struct Derived : Base {
public:
  using Base::Base;
  using Base::calc;
  using Base::read;
  using Base::x;
  int calc(int a, int b) const;
};

constexpr Base::Base(int a, int b) : x(a + b) {}

int Base::read() const { return x; }

int Base::calc(int n) const { return x + n; }

int Derived::calc(int a, int b) const { return x + a + b; }
